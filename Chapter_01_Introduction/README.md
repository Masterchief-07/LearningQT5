# Chapter 01 — Introduction to Qt 5.15

Welcome to the first chapter of this course. Here you will learn what Qt is, why we focus on Qt 5.15 LTS, how the framework is organized, and how to build your first program with **QMake** and optionally **Qt Creator**.

---

## What is Qt?

**Qt** is a mature C++ framework for building graphical user interfaces, tools, and cross-platform applications. It provides not only widgets and rendering, but also networking, databases, concurrency, internationalization, and many other building blocks in a consistent API.

### A short history

- **1991** — Qt development began at **Trolltech** (originally “Quasar Technologies”) in Norway. The name “Qt” was chosen partly for its sound in “cute” and as a play on the X11 toolkit naming tradition.
- Over the years, Qt grew from a GUI toolkit into a full application development platform.
- **Nokia** acquired Trolltech in 2008; later stewardship moved to **Digia** and then **The Qt Company**, which remains a primary maintainer and commercial licensor today.
- The ecosystem also includes the **Qt Project** and community contributions under open-source licenses.

Knowing this history helps you interpret older blog posts, books, and forum answers that still mention Trolltech or Nokia-era Qt.

---

## Philosophy: “Write once, compile anywhere”

Qt’s design goal is **cross-platform development from a single codebase**. You write C++ (and optionally QML) against Qt’s APIs; then you build on **Windows**, **macOS**, **Linux**, **embedded Linux**, and other platforms where Qt is ported.

Important nuances for beginners:

- **“Write once”** refers to *source* portability. You still **compile separately** on each platform (or use cross-compilation for embedded targets).
- Qt **abstracts** the native windowing system, input, fonts, and many OS differences so your application logic stays portable.
- Platform-specific code is possible when you need it (e.g. native APIs), but most learning apps stay entirely on Qt APIs.

---

## Licensing: open source vs commercial

Qt is **dual-licensed** (and historically multi-licensed). For learning and many real projects, the open-source side is enough; for some closed proprietary products, a **commercial license** from The Qt Company may be required.

### Open source (typical choices)

- **LGPL v3** — Often used when you link dynamically to Qt and meet LGPL obligations (among them: allowing users to replace the Qt libraries you ship). Details matter for your distribution model; read the license text or get legal advice for production shipping.
- **GPL v2 / v3** — Common for fully open-source applications that are happy to release under GPL-compatible terms.

### Commercial

- **Commercial license** — Paid license from The Qt Company (and sometimes partners) when you need different terms, extra tooling, or official support packages aligned with commercial use.

**Takeaway for this course:** Use Qt under the license that matches *how you will distribute* your software. For personal learning, open-source licenses are usually sufficient; for a commercial product, plan licensing early.

---

## Why Qt 5.15 LTS?

**Qt 5.15** is the **last long-term support (LTS) release** in the **Qt 5** series. That matters because:

1. **Stability** — LTS branches receive extended maintenance (with constraints depending on license/support), which suits teaching and production baselines.
2. **Wide adoption** — Many codebases, tutorials, and third-party materials still target Qt 5; skills transfer well to Qt 6 with adjustments.
3. **Predictable scope** — Qt 5.15 is a fixed line in the sand for “classic” widgets, older QML versions, and tooling habits (e.g. QMake-centric workflows) that this course emphasizes.

Qt 6 is the current major line for new projects, but **Qt 5.15 LTS** remains an excellent choice for learning **widgets**, **signals/slots**, and **QMake** without immediately navigating every Qt 6 migration detail.

---

## Qt architecture: modules at a glance

Qt splits functionality into **modules**. Your `.pro` file (or CMake) declares which modules you need; the build system links the right libraries.

| Module (concept) | Role |
|------------------|------|
| **Qt Core** | Non-GUI essentials: event loop, objects, strings, containers, timers, threads (`QThread`), file I/O, JSON, etc. |
| **Qt GUI** | Windowing integration, images, fonts, OpenGL/Vulkan-related types (level of detail varies by Qt version). |
| **Qt Widgets** | Classic desktop UI: `QApplication`, `QMainWindow`, buttons, layouts, dialogs. |
| **Qt Quick / QML** | Declarative UI with the **Qt Quick** runtime; good for fluid, animated interfaces. |
| **Qt Network** | TCP/UDP, HTTP, SSL/TLS (where configured), bearer management. |
| **Qt SQL** | Database access via drivers (SQLite, PostgreSQL, etc., depending on build). |
| **Qt Concurrent** | High-level parallel algorithms and thread pool helpers on top of Qt’s threading model. |

There are many more modules (Bluetooth, WebEngine, Charts, etc.). As a beginner, **Qt Core** + **Qt Widgets** (or **Qt Quick** if you choose a QML-first path) is enough to start.

---

## Qt Creator: the IDE in brief

**Qt Creator** is the official IDE tailored for Qt projects. You do not *have* to use it (you can build from the command line), but it integrates the workflow nicely.

Typical areas inside Qt Creator:

1. **Projects** — Opens `.pro` (QMake) or `CMakeLists.txt` files, configures kits (compiler, Qt version, debugger).
2. **Editor** — C++ and QML editing, code navigation, and Qt-specific helpers.
3. **Designer** — Visual design for **Qt Widgets** (`.ui` files). For Qt Quick, use the **Qt Quick Designer** / form editor depending on version.
4. **Debugger** — Tight integration with **gdb**, **lldb**, or the Windows debugger, including pretty-printers for Qt types when configured.

For this chapter’s console example, Designer is not used yet; the important part is opening the project and pressing **Run**.

---

## The Qt meta-object system (introductory)

Qt extends standard C++ with the **meta-object system**, which powers introspection and Qt’s **signals and slots**.

### `moc` (Meta-Object Compiler)

For classes that use Qt features such as **signals**, **slots**, or **`Q_PROPERTY`**, you run **`moc`** (usually automatically via **qmake** or CMake) on your header. `moc` generates extra C++ that registers methods and types with Qt’s runtime.

Beginner mental model:

- You write a class inheriting `QObject` (directly or indirectly).
- You mark some methods as `signals:` or `slots:` in the class under a `Q_OBJECT` macro.
- The build invokes `moc`, which emits glue code so Qt can **connect** senders and receivers safely across threads (with queued connections) and emit signals dynamically.

### Signals and slots (concept)

- A **signal** is an event notification (e.g. “button was clicked”).
- A **slot** is a function that can run in response.
- **`QObject::connect`** wires a signal to a slot (or to a lambda in modern Qt).

You will use signals and slots heavily starting in the next chapters. The **hello world** example below does not need `Q_OBJECT` or `moc` yet—it only uses `QCoreApplication` and `qDebug()`.

---

## Your first Qt program (walkthrough)

This course ships a minimal **console** example at:

`examples/01_hello_world/`

### Source: `main.cpp`

```cpp
#include <QCoreApplication>
#include <QDebug>

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    qDebug() << "Hello, World! Welcome to Qt 5.15!";

    return 0;
}
```

**Line by line:**

1. **`#include <QCoreApplication>`** — Pulls in the class that represents a **non-GUI** Qt application: it initializes Qt’s infrastructure (plugins, codecs, some platform glue) and owns the **event loop** when you use one.
2. **`#include <QDebug>`** — Declares **`qDebug()`**, a stream-style helper for debug output (often visible in Qt Creator’s “Application Output” or your terminal).
3. **`QCoreApplication app(argc, argv);`** — Constructs the application object. Passing **`argc`/`argv`** lets Qt parse standard arguments (e.g. `-platform` on some setups). Even if you return immediately without calling `app.exec()`, constructing `app` is good practice so Qt initializes consistently.
4. **`qDebug() << "...";`** — Prints a line. In production code you might use logging categories; for learning, `qDebug()` is ideal.
5. **`return 0;`** — Exits `main`. We are not running an event loop yet (`app.exec()`), so the program ends after printing.

### Project file: `hello_world.pro`

```pro
QT       += core
QT       -= gui

TARGET    = hello_world
CONFIG   += console c++11
CONFIG   -= app_bundle

TEMPLATE  = app

SOURCES  += main.cpp
```

**What each part does:**

- **`QT += core`** — Links the **Qt Core** module (always needed for `QCoreApplication`).
- **`QT -= gui`** — Explicitly avoids pulling in the **Qt GUI** module for this console sample (clear intent; slightly redundant if nothing GUI is used, but excellent for teaching).
- **`TARGET = hello_world`** — Name of the built executable.
- **`CONFIG += console`** — On Windows, builds a **console** subsystem app so you see output in a terminal; on Unix-like systems this is mostly harmless.
- **`CONFIG += c++11`** — Requests C++11; Qt 5.15 works with newer standards too—your kit can override or you can bump this later (e.g. `c++17`).
- **`CONFIG -= app_bundle`** — On macOS, avoids creating an `.app` bundle for this simple console tool (optional clarity for cross-platform `.pro` files).
- **`TEMPLATE = app`** — Builds an **application** (not a library).
- **`SOURCES += main.cpp`** — Lists translation units to compile.

### Build from the command line (QMake)

From the `examples/01_hello_world` directory:

```bash
qmake hello_world.pro
make        # or nmake / jom on Windows MSVC, or mingw32-make
```

On Windows with Qt’s command prompt, `qmake` and the right `make` are usually on your `PATH` for the selected kit.

Run the produced `hello_world` executable; you should see the greeting in the console or Application Output pane.

### Open in Qt Creator

1. **File → Open File or Project…** → select `hello_world.pro`.
2. Choose a **kit** (Desktop Qt 5.15.x with your compiler).
3. **Build** then **Run**.

---

## Best practices (Chapter 01)

1. **Use QMake for Qt 5 projects in this course** — `qmake` understands Qt modules, `moc`, `uic`, and `rcc` integration. CMake is common in industry for Qt 6; mastering QMake first matches Qt 5.15 workflows and many existing codebases.
2. **Organize headers and sources** — Keep **public headers** (`include/` or next to `.cpp` for tiny samples) separate from **implementation** in larger apps; in `.pro`, use `HEADERS +=` and `SOURCES +=` explicitly as the project grows.
3. **One `QCoreApplication` or `QApplication` per process** — Create a single application object in `main` and pass `argc`/`argv`.
4. **Prefer Qt string and container types when interfacing with Qt APIs** — e.g. `QString`, `QList`, where the API expects them; mixing `std::string` is fine in your own code but convert at boundaries when needed.
5. **Read compiler and `moc` errors carefully** — Missing `Q_OBJECT`, wrong `connect` signatures, or forgotten `HEADERS` entries in `.pro` are common beginner pitfalls; fixing them early builds good habits.

---

## What’s next?

In upcoming chapters you will:

- Use **`QApplication`** and a **window** (widgets).
- Write classes with **`Q_OBJECT`**, **signals**, and **slots**.
- Run the **event loop** with **`app.exec()`** so the UI stays responsive.

For now, ensure you can **build and run** `examples/01_hello_world` with **QMake** and optionally **Qt Creator**. That verifies your toolchain and sets the foundation for everything that follows.

---

## Quick reference — files in this chapter

| Path | Purpose |
|------|---------|
| `examples/01_hello_world/main.cpp` | Minimal Qt console hello world |
| `examples/01_hello_world/hello_world.pro` | QMake project for the example |

Happy coding with **Qt 5.15**!
