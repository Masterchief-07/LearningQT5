# Chapter 03 — Qt Core Fundamentals

This chapter introduces the ideas that every Qt application builds on: **QObject**, **signals and slots**, **properties**, **parent–child ownership**, and a few **essential types**. Qt 5.15 uses these patterns everywhere in Core, Widgets, and QML.

---

## 1. QObject — the heart of Qt

### Inheritance model

Most framework types that participate in events, signals, or the object tree inherit **`QObject`**. Value types such as **`QString`**, **`QDate`**, **`QPoint`**, and **`QVariant`** do **not** inherit `QObject`; they are copyable values, not “Qt objects” in the ownership/signal sense.

```cpp
#include <QObject>
#include <QString>

class MyWorker : public QObject  // participates in signals, slots, parenting
{
    Q_OBJECT
    // ...
};

QString text = "hello";  // value type — no QObject, no signals
```

### The `Q_OBJECT` macro

Put **`Q_OBJECT`** in the `private` section of every `QObject` subclass that uses **signals**, **slots**, or **Q_PROPERTY**. The macro expands to declarations the meta-object system needs.

```cpp
class Device : public QObject
{
    Q_OBJECT   // required for signals/slots/properties on this class

public:
    explicit Device(QObject *parent = nullptr);
};
```

Without `Q_OBJECT`, the compiler will not see generated meta-object code for that class, and you will get link or MOC errors when you add signals or slots.

### Meta-Object Compiler (moc)

**moc** reads your header (and sometimes `.cpp` files with `#include "file.moc"`) and generates C++ that registers signals, slots, and properties with Qt’s meta-object system. Typical output: **`moc_devicename.cpp`** (or similar) compiled into your target.

- **What moc does:** emits tables and functions so `connect()`, `property()`, introspection, and QML bindings can work at runtime.
- **Why it exists:** C++ has no native reflection; Qt adds a small code-generation step instead of heavy runtime parsing.

Your build system (`qmake`, CMake with `AUTOMOC`, etc.) runs moc automatically when it sees `Q_OBJECT`.

### QObject is non-copyable

`QObject` **cannot** be copied or assigned. Each instance has a unique identity (object name, parent, signal connections). If you need many similar objects, create multiple instances or use composition with value types.

```cpp
// QObject(const QObject &) = delete;   // conceptual — do not copy QObjects
// QObject &operator=(const QObject &) = delete;
```

---

## 2. Signals and slots

Signals and slots are Qt’s **type-safe, decoupled** alternative to raw callbacks or the classic observer pattern: the sender does not need to know the receiver’s concrete type beyond the connection.

### Declaring signals

Signals are declared in a **`signals:`** section. You **never** implement signal bodies; moc generates the machinery. Use **`emit`** to invoke them from your class (see below).

```cpp
class Sensor : public QObject
{
    Q_OBJECT

signals:
    void readingReady(double value);
    void errorOccurred(const QString &message);
};
```

### Declaring slots

Slots are ordinary functions marked in **`public slots:`**, **`protected slots:`**, or **`private slots:`** (or, in Qt5+, can be any `public`/`protected`/`private` function if you use the pointer-to-member `connect` syntax).

```cpp
class Display : public QObject
{
    Q_OBJECT

public slots:
    void showValue(double v);

private slots:
    void onTimeout();
};
```

### Old `SIGNAL` / `SLOT` syntax (still available)

String-based connection: works with old code and dynamic scenarios, but **errors are found at runtime**, not compile time.

```cpp
connect(sender, SIGNAL(valueChanged(int)), receiver, SLOT(setValue(int)));
```

### New syntax (Qt 5) — **preferred**

Pointer-to-member form: **compile-time** checking of signal/slot signatures.

```cpp
connect(sender, &Sender::valueChanged, receiver, &Receiver::setValue);
```

### Lambda connections

For short, one-off handlers, connect a signal to a lambda:

```cpp
connect(button, &QPushButton::clicked, []() {
    qDebug() << "clicked";
});
```

Capture what you need (`this`, local variables) carefully to avoid dangling references.

### `emit`

`emit` is a macro that expands to a normal call; it documents intent. Emit from **inside** the class that owns the signal:

```cpp
void Counter::setValue(int v)
{
    if (m_value != v) {
        m_value = v;
        emit valueChanged(v);
    }
}
```

### Connection types (`Qt::ConnectionType`)

- **`Qt::AutoConnection`** (default): if sender and receiver live in the **same thread**, behaves like **Direct**; if **different threads**, behaves like **Queued**.
- **`Qt::DirectConnection`**: slot runs **immediately** in the **emitter’s thread** (like a direct function call).
- **`Qt::QueuedConnection`**: slot is queued on the **receiver’s thread** event loop — safe for cross-thread UI updates.

```cpp
connect(a, &A::sig, b, &B::slot, Qt::QueuedConnection);
```

### Disconnecting

Remove connections with **`disconnect()`** overloads:

```cpp
disconnect(sender, nullptr, receiver, nullptr);  // all from sender to receiver
disconnect(connectionHandle);                     // if you stored QMetaObject::Connection
```

### Best practices

- Prefer **pointer-to-member** `connect` over `SIGNAL`/`SLOT`.
- Use **lambdas** for small, local reactions; use named slots for logic reused or tested in several places.
- Match parameter types between signal and slot (or use lambdas to adapt).

The example project **`examples/01_signals_slots`** demonstrates new-style and lambda connections.

---

## 3. `Q_PROPERTY` system

`Q_PROPERTY` exposes a C++ value through Qt’s **meta-object system**: readable name, getter, optional setter, and optional **NOTIFY** signal.

### Declaration

```cpp
Q_PROPERTY(QString title READ title WRITE setTitle NOTIFY titleChanged)
```

Common flags: **`READ`**, **`WRITE`**, **`NOTIFY`**, **`MEMBER`**, **`RESET`**, **`STORED`**, **`DESIGNABLE`**, etc.

### Why properties matter

- **QML:** bindings and updates often rely on `NOTIFY` signals.
- **Introspection:** `QObject::property()` / `setProperty()` by name.
- **Tools:** Qt Designer and other tools can discover editable attributes.

### `MEMBER` shortcut

You can bind a property directly to a member; you may still want **`NOTIFY`** for QML:

```cpp
Q_PROPERTY(int count MEMBER m_count NOTIFY countChanged)
```

### Best practice

For types exposed to QML or dynamic APIs, **always provide a `NOTIFY` signal** and emit it only when the value actually changes (same pattern as signals for setters).

See **`examples/02_properties`** for `Person` with `name` and `age`, plus dynamic `setProperty`.

---

## 4. Parent–child memory management

### Ownership tree

Every **`QObject`** may have a **`parent`** pointer. When the parent is destroyed, it **deletes all its children** recursively. This is the default pattern for widgets, timers, and many helpers.

```cpp
auto *parent = new QObject;
auto *child = new QObject(parent);  // parent owns child — do not delete child manually
delete parent;  // child is deleted automatically
```

### Heap allocation with `new` and parent

```cpp
QTimer *timer = new QTimer(this);  // destroyed when `this` is destroyed
```

### Why this reduces manual `delete`

Most UI and long-lived objects form a tree rooted at the application or a window. Setting **`parent`** (or passing **`this`** in constructors) ties lifetime to that tree and avoids leaks when exceptions or early returns are less of an issue than in raw C++.

### Non-QObject resources

For non-`QObject` data, use RAII helpers:

- **`QScopedPointer`** — unique ownership, stack-like lifetime.
- **`QSharedPointer`** — shared ownership with reference counting.

```cpp
QScopedPointer<QFile> file(new QFile("data.txt"));
```

### Best practice

When you **`new` a `QObject`**, pass a **valid parent** whenever the object’s lifetime should match a parent object (almost always for children of a widget or long-lived controller).

**`examples/03_parent_child_memory`** prints construction and destruction order so you can see **bottom-up** child destruction.

---

## 5. Essential Qt types (brief)

### `QString`

Unicode text; use it instead of `std::string` for Qt APIs.

```cpp
QString s = QStringLiteral("Hello");
s.append(" world");
```

### `QStringList`

List of strings: `QStringList list = {"a", "b"};`

### `QVariant`

Holds many Qt/C++ types in a type-erased container; used by properties, models, and settings.

```cpp
QVariant v = 42;
int n = v.toInt();
```

### `QDebug` and `qDebug()`

Stream human-readable output for debugging; overload `operator<<` for your types to log them nicely.

```cpp
#include <QDebug>

qDebug() << "value:" << 3.14 << "name:" << QString("pi");
```

---

## Building the chapter examples

From each example directory, run:

```bash
qmake
make        # or nmake / mingw32-make on Windows
```

Or open the `.pro` files in Qt Creator and build the **`signals_slots`**, **`properties`**, and **`parent_child_memory`** targets.

---

## Summary

| Topic | Takeaway |
|--------|----------|
| **QObject** | Base for signals, slots, parenting; non-copyable; needs `Q_OBJECT` + moc when using meta features. |
| **Signals/slots** | Prefer Qt5 pointer `connect`; use connection types for threads; disconnect when needed. |
| **Q_PROPERTY** | Enables introspection and QML; pair with `NOTIFY` when values change. |
| **Parent/child** | Pass `parent` to `new QObject(...)` to get automatic cleanup. |
| **Types / logging** | `QString`, `QStringList`, `QVariant`, and `qDebug()` for everyday work. |

Next steps: apply these patterns in widgets (Chapter 04+) and QML where bindings consume properties and signals.
