# Chapter 14 — Multithreading (Qt 5.15)

This chapter explains **why** and **how** to use multiple threads in Qt: the **event loop**, **thread affinity**, the **worker object** pattern with **`QThread`**, **`QtConcurrent`**, **synchronization** primitives, and **signals/slots** across threads. You will keep the **GUI responsive** while heavy work runs elsewhere.

---

## 1. Why Multithreading?

A **GUI application** has a **main thread** that runs Qt’s **event loop**: it paints widgets, handles clicks, timers, and network completion callbacks. If you run a **long operation** on that thread—tight loops, big file reads, synchronous network, or heavy math—the loop **stalls**: the window **freezes**, progress bars **do not update**, and the OS may mark the app as “not responding”.

**Typical work to move off the UI thread**

| Kind of work | Risk on main thread |
|--------------|---------------------|
| **Heavy computation** | UI freezes until the loop finishes. |
| **File I/O** (large reads/writes) | Same; disk latency blocks the event loop. |
| **Network I/O** (if synchronous) | Waits on the socket; use async APIs on main thread *or* work in a worker. |

**Goal:** Keep **short** work on the **main thread**; run **long** work in a **worker thread** and **report back** with **signals** or **`QFuture`**.

---

## 2. Qt Event Loop and Thread Affinity

### 2.1 Event loop per thread

When a **`QThread`** is **started**, Qt can run an **event loop** for that thread (the same idea as **`QApplication::exec()`** on the main thread). Timers, queued meta-calls, and some socket notifiers are dispatched in **that** thread’s loop.

You rarely call **`exec()`** on worker threads yourself when you use **`moveToThread()`**—the thread’s loop is already there to deliver **queued** slots and events to objects living on that thread.

### 2.2 Thread affinity

Every **`QObject`** has **thread affinity**: the thread in which it **lives**. Affinity matters for **timers**, **children**, and **which thread runs a slot** when the connection is **queued**.

- **`QObject::thread()`** — thread the object is affiliated with.  
- **`QObject::moveToThread(QThread *target)`** — changes affinity; must be done when the object is **not** processing events from another thread (typically before **`QThread::start()`**, from the owning thread).

**Rule of thumb:** Only touch **GUI widgets** from the **main (GUI) thread**. A **`QWidget`** must stay on the thread that created it (usually the main thread).

### 2.3 Signals and slots across threads

If the **sender** and **receiver** live in **different** threads and you use the default **`Qt::AutoConnection`**, Qt often uses **`Qt::QueuedConnection`**: the slot runs **later** on the **receiver’s** thread, via the event loop—**no** cross-thread direct calls to **`QObject`** methods from the wrong thread.

```cpp
// Sender on thread A, receiver on thread B → slot runs on B (queued).
connect(worker, &Worker::progress, this, &MainWindow::onProgress);
```

---

## 3. `QThread` Basics

**`QThread`** represents a separate **thread of execution** in the OS. Qt wraps **starting**, **stopping**, and **signaling** when the thread **finishes**.

### 3.1 Starting and stopping

```cpp
QThread *thread = new QThread(this);   // or no parent if you manage lifetime
thread->start();   // OS thread begins; event loop runs when appropriate
// ...
thread->quit();    // exit event loop when control returns to it
thread->wait();   // block until thread has actually stopped (use carefully from UI)
```

Prefer **`quit()`** + **`finished()`** + **`deleteLater()`** over **`terminate()`**—**`terminate()`** is **unsafe** for C++ objects.

### 3.2 Pattern A: Subclass `QThread` and override `run()` — discouraged for most apps

```cpp
class PrimeThread : public QThread
{
    Q_OBJECT
protected:
    void run() override {
        // Long work here — but: hard to reuse slots, easy to misuse QObjects
        for (int i = 0; i < huge; ++i) { /* ... */ }
    }
};
```

**Why Qt discourages this for typical work:** **`run()`** is not a **`QObject`** event handler; mixing many **`QObject`** features, timers, and clean shutdown is **easier** with a **worker object** on a **default `QThread`**.

### 3.3 Pattern B: Worker object + `moveToThread()` — **recommended**

You put work in a **`QObject`** subclass with **slots**, **move** it to a **`QThread`**, and **connect** **`started()`** to your **work slot**. Communication back to the UI is via **signals**.

```cpp
class Worker : public QObject {
    Q_OBJECT
public slots:
    void doWork() { /* ... */ }
signals:
    void finished();
};
```

This matches Qt’s documentation and scales to **cancellation**, **progress**, and **multiple jobs**.

---

## 4. Worker Object Pattern (Step by Step)

### 4.1 Worker with a work slot

```cpp
// worker.h
class Worker : public QObject
{
    Q_OBJECT
public:
    explicit Worker(QObject *parent = nullptr) : QObject(parent) {}

public slots:
    void doWork();

signals:
    void progress(int percent);
    void resultReady(const QString &summary);
    void finished();   // work + cleanup signal for thread shutdown
};
```

```cpp
// worker.cpp
void Worker::doWork()
{
    for (int step = 0; step <= 100; ++step) {
        // ... real work ...
        emit progress(step);
    }
    emit resultReady(QStringLiteral("Done"));
    emit finished();
}
```

### 4.2 Wire thread and worker (typical bootstrap)

Create **`QThread`** and **`Worker`** **without** making the worker a child of a **widget** (often **no parent** for the worker, or parent only if you manage lifetime explicitly). **Move** the worker to the thread, then **connect**:

```cpp
QThread *thread = new QThread;
Worker *worker = new Worker;   // no parent, or parent that outlives the thread

worker->moveToThread(thread);

// 1) Thread starts → run work on worker thread
QObject::connect(thread, &QThread::started, worker, &Worker::doWork);

// 2) Worker done → ask thread to quit its event loop
QObject::connect(worker, &Worker::finished, thread, &QThread::quit);

// 3) After quit, delete worker and thread on their respective threads
QObject::connect(worker, &Worker::finished, worker, &QObject::deleteLater);
QObject::connect(thread, &QThread::finished, thread, &QObject::deleteLater);

thread->start();
```

**Notes**

- **`setLimit()`** / **`prepare()`**-style methods should run on the thread that **owns** the worker **before** **`start()`**, or via **`QMetaObject::invokeMethod(..., Qt::QueuedConnection)`** if you must call from another thread.
- **`deleteLater()`** on **`finished`** ensures **`Worker`** is destroyed on **its** thread after the last events are processed.

### 4.3 Passing parameters to `doWork()`

**`QThread::started`** has **no** arguments. Common options:

```cpp
// Option A: set state before start()
worker->setUpperBound(500000);
thread->start();

// Option B: lambda (Qt 5)
connect(thread, &QThread::started, worker, [worker]() {
    worker->doWorkWithArg(12345);
});
```

The **example `01_worker_thread`** uses **Option A**.

---

## 5. `QtConcurrent`

**`QtConcurrent`** runs tasks in **Qt’s global thread pool** so you **do not** manage **`QThread`** manually for many **simple** jobs.

### 5.1 Project file

```pro
QT += concurrent
```

Often **`QT += core concurrent`** for console tools, or add **`concurrent`** next to **`widgets`** for GUI apps that use **`QFutureWatcher`**.

### 5.2 `QtConcurrent::run()` — function in the pool

```cpp
#include <QtConcurrent>

qulonglong factorial(int n)
{
    qulonglong f = 1;
    for (int i = 2; i <= n; ++i)
        f *= static_cast<qulonglong>(i);
    return f;
}

QFuture<qulonglong> future = QtConcurrent::run(factorial, 12);
future.waitForFinished();
qulonglong value = future.result();
```

You can **`run`** a **lambda** or a **member function** with **`std::bind`** / lambda wrapping **`this`**.

### 5.3 `QFuture` and `QFutureWatcher`

**`QFuture`** holds the **asynchronous result**. **`QFutureWatcher`** emits **`finished()`** when the future **completes**—ideal for **UI** or **event-loop** integration.

```cpp
QFutureWatcher<qulonglong> *watcher = new QFutureWatcher<qulonglong>(this);
connect(watcher, &QFutureWatcher<qulonglong>::finished, this, [watcher]() {
    qDebug() << watcher->result();
    watcher->deleteLater();
});
watcher->setFuture(QtConcurrent::run(factorial, 15));
```

### 5.4 `map`, `mapped`, `filter`, `filtered`, `blockingMapped`, …

For **containers**, Qt can **split** work across threads:

```cpp
QList<int> inputs = {1, 2, 3, 4, 5};
auto square = [](int x) { return x * x; };

QFuture<int> future = QtConcurrent::mapped(inputs, square);
future.waitForFinished();
for (int i = 0; i < future.resultCount(); ++i)
    qDebug() << future.resultAt(i);
```

- **`mapped`** — **read-only** mapping; results appear in the **`QFuture`**.  
- **`map`** — can **modify** sequences **in place** (different overloads).  
- **`filtered` / `filter`** — keep elements that match a **predicate**.  
- **`blockingFilteredReduced`** / **`mappedReduced`** — combine **map** or **filter** with a **reduce** step (e.g. sum or merge results).  
- **`blockingMapped`** — **blocks** until done; returns container directly (no **`QFuture`** in the simple API).

Use the **right** overload for your Qt version; **`02_qt_concurrent`** demonstrates **`run`**, **`QFutureWatcher`**, and **`mapped`**.

---

## 6. Thread Safety

### 6.1 `QMutex` and `QMutexLocker`

Protect **shared mutable data** accessed from **more than one** thread:

```cpp
#include <QMutex>
#include <QMutexLocker>

class Counter {
    mutable QMutex m_mutex;
    int m_value = 0;
public:
    void increment() {
        QMutexLocker lock(&m_mutex);
        ++m_value;
    }
    int value() const {
        QMutexLocker lock(&m_mutex);
        return m_value;
    }
};
```

**`QMutexLocker`** is **RAII**: the mutex is **unlocked** when **`lock`** goes out of scope—even if an **exception** is thrown (uncommon in Qt code, but good style).

### 6.2 `QReadWriteLock`

**Many readers, one writer:** concurrent **`lockForRead()`** calls are allowed; **`lockForWrite()`** excludes everyone else.

```cpp
QReadWriteLock rw;
// readers: QReadLocker locker(&rw);
// writer:  QWriteLocker locker(&rw);
```

### 6.3 `QWaitCondition`

Wake **waiting** threads when a **condition** becomes true—usually together with a **`QMutex`** (same idea as **condition variables**).

```cpp
QMutex mutex;
QWaitCondition condition;
bool ready = false;

// Waiter
QMutexLocker locker(&mutex);
while (!ready)
    condition.wait(&mutex);

// Signaler
QMutexLocker locker(&mutex);
ready = true;
condition.wakeAll();
```

### 6.4 `QAtomicInteger` / `QAtomicPointer`

**Lock-free** atomic operations for **simple** counters and flags when profiling shows mutex contention (still **use mutexes** by default until you know you need atomics).

```cpp
#include <QAtomicInteger>

QAtomicInt counter(0);
counter.fetchAndAddRelaxed(1);
```

---

## 7. Signals and Slots Across Threads

| Connection type | Behavior |
|-----------------|----------|
| **`Qt::AutoConnection`** (default) | **Same** thread → **`DirectConnection`**. **Different** threads → **`QueuedConnection`**. |
| **`Qt::DirectConnection`** | Slot runs **immediately** in the **emitter’s** thread—**unsafe** if the slot touches **GUI** or **thread-local** state belonging to another thread. |
| **`Qt::QueuedConnection`** | Slot is **queued** on the **receiver’s** event loop; runs **later** on the **receiver’s** thread. |
| **`Qt::BlockingQueuedConnection`** | Like **queued**, but the **emitter blocks** until the slot **returns**. **Deadlock** if emitter and receiver share the same thread—**avoid** on the **UI** thread unless you are certain. |

**Example: force queued (document intent)**

```cpp
connect(worker, &Worker::progress, this, &MainWindow::onProgress,
        Qt::QueuedConnection);
```

---

## 8. Best Practices (Checklist)

1. **Never** call **GUI** APIs (**`QWidget`**, **`QPixmap`** loaded for widgets, etc.) from a **worker** thread—**emit signals** and update the UI in **main-thread** slots.  
2. Prefer the **worker object** + **`moveToThread()`** pattern over **`QThread::run()`** for **`QObject`**-centric work.  
3. **Protect** shared mutable state with **`QMutex`**; use **`QMutexLocker`** for **scoped** lock/unlock.  
4. For **short**, **self-contained** tasks, **`QtConcurrent::run`** (and **`mapped`**, etc.) often **simplifies** code.  
5. Use **`QFutureWatcher`** in **GUI** code to react when **`QtConcurrent`** finishes.  
6. Shut down threads with **`quit()`** and **`wait()`** (or **`finished`** + **`deleteLater()`**) instead of **`terminate()`**.  
7. Treat **`BlockingQueuedConnection`** as **advanced**—easy to **deadlock**.

---

## 9. Examples in This Chapter

| Example | What it shows |
|---------|----------------|
| **`examples/01_worker_thread`** | **GUI**: prime counting in a **worker** on **`QThread`**, **`progress`**, **`resultReady`**, **`moveToThread()`**. |
| **`examples/02_qt_concurrent`** | **Console**: **`QtConcurrent::run`**, **`QFutureWatcher`**, **`QtConcurrent::mapped`**. |

Build from each folder with **qmake** and **make** / **nmake** / **jom**, or open the **`.pro`** file in **Qt Creator**.

---

## 10. Further Reading

- [QThread class](https://doc.qt.io/qt-5/qthread.html)  
- [QtConcurrent](https://doc.qt.io/qt-5/qtconcurrent-index.html)  
- [Threads and QObjects](https://doc.qt.io/qt-5/threads-qobject.html)  
- [Synchronizing Threads](https://doc.qt.io/qt-5/threads-synchronizing.html)

---

*Chapter 14 — Multithreading — Qt 5.15 beginner course.*
