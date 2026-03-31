# Chapter 04 — Qt Widgets Basics

This chapter introduces the **Qt Widgets** module: the application object, the main window pattern, common controls, actions, and how events flow through widgets. Examples use **Qt 5.15** and **C++11**.

---

## 1. QApplication and the Event Loop

### QApplication vs QCoreApplication

| Class | Typical use |
|--------|-------------|
| **QCoreApplication** | Non-GUI programs (timers, sockets, files, console tools). No widgets, no event delivery for paint or input in the GUI sense. |
| **QApplication** | GUI applications. Subclass of `QCoreApplication`; adds font settings, clipboard, high-DPI behavior, and everything needed for **widgets**. |

Rule of thumb: if your `main()` shows any `QWidget`, use **`QApplication`**.

### Starting the event loop with `exec()`

After you create widgets and call `show()`, nothing appears “by itself” in a loop you write. Qt drives the program with an **event loop**:

```cpp
QApplication app(argc, argv);
MainWindow w;
w.show();
return app.exec();  // blocks until quit; dispatches events
```

- **`app.exec()`** runs until the application quits (for example when the last window is closed or `QApplication::quit()` is called).
- While it runs, Qt **delivers events**: mouse, keyboard, paint, resize, timers, sockets, etc.

### One QApplication per process

You must create **exactly one** `QApplication` (or `QCoreApplication`) object in `main()` before using most Qt facilities. A second instance in the same process is not supported.

---

## 2. QWidget — the foundation

**`QWidget`** is the base class for almost all visual elements in Qt Widgets.

### Window vs child widget

- **Window** (top-level): has a frame and title bar (on desktop). Created with `Qt::Window` flag or by being shown without a parent. Examples: `QMainWindow`, `QDialog`, or a plain `QWidget` with no parent.
- **Child widget**: has a **parent** `QWidget`. It is clipped and positioned inside the parent’s coordinate system. Layouts (`QVBoxLayout`, etc.) manage geometry for children.

### Common API

```cpp
QWidget w;
w.setWindowTitle("Hello");
w.resize(400, 300);
w.show();           // visible (may still be minimized or behind others)
```

- **`show()`** — makes the widget visible (non-modal).
- **`resize(w, h)`** — sets size in pixels (subject to layout and constraints).
- **`setWindowTitle()`** — title bar text for top-level windows.

---

## 3. QMainWindow — the standard application shell

**`QMainWindow`** is designed for **one main window** with fixed “regions”:

| Area | Role |
|------|------|
| **Central widget** | Your main content (e.g. editor, canvas). **Exactly one** central widget; use `setCentralWidget()`. |
| **Menu bar** | `menuBar()` — menus and `QAction`s. |
| **Tool bars** | `addToolBar()` — quick access to the **same** `QAction`s as menus. |
| **Status bar** | `statusBar()` — short messages, permanent widgets. |
| **Dock widgets** | `QDockWidget` — panels that dock to sides; optional. |

Without a central widget, the main window looks empty and behavior can be confusing—**always** set one for real apps.

---

## 4. Common widgets (quick reference)

Below: one-line role + minimal pattern. All live in `QtWidgets`.

### QPushButton

Clickable button; emits **`clicked()`**.

```cpp
auto *btn = new QPushButton("OK", parent);
connect(btn, &QPushButton::clicked, []() { /* ... */ });
```

### QLabel

Static or rich text; can show **pixmaps** (`setPixmap`).

```cpp
auto *lab = new QLabel("Name:", parent);
```

### QLineEdit

Single line of text; signals like **`textChanged(const QString&)`**, **`returnPressed()`**.

```cpp
auto *edit = new QLineEdit(parent);
connect(edit, &QLineEdit::textChanged, [](const QString &t) { /* ... */ });
```

### QTextEdit

Multi-line rich text editor.

```cpp
auto *te = new QTextEdit(parent);
te->setPlainText("Hello");
```

### QCheckBox

On/off; **`toggled(bool)`** or **`stateChanged(int)`**.

```cpp
auto *cb = new QCheckBox("Enable", parent);
connect(cb, &QCheckBox::toggled, [](bool on) { /* ... */ });
```

### QRadioButton

Mutually exclusive choice when grouped (often inside **`QButtonGroup`** or **`QGroupBox`**).

```cpp
auto *g = new QGroupBox("Theme", parent);
auto *dark = new QRadioButton("Dark", g);
auto *light = new QRadioButton("Light", g);
```

### QGroupBox

Groups related controls with a titled border.

```cpp
auto *box = new QGroupBox("Options", parent);
auto *layout = new QVBoxLayout(box);
layout->addWidget(new QCheckBox("A"));
```

### QComboBox

Dropdown list; **`currentIndexChanged`**, **`currentTextChanged`**.

```cpp
auto *combo = new QComboBox(parent);
combo->addItems({"Small", "Medium", "Large"});
```

### QSpinBox

Integer with arrows; **`valueChanged(int)`**.

```cpp
auto *spin = new QSpinBox(parent);
spin->setRange(0, 100);
```

### QSlider

Range control; **`valueChanged(int)`** (also **`sliderMoved`** while dragging).

```cpp
auto *slider = new QHorizontalSlider(parent);
slider->setRange(0, 100);
```

### QProgressBar

Shows 0–100% (or custom range); often driven by a slider or work thread via signals.

```cpp
auto *bar = new QProgressBar(parent);
bar->setRange(0, 100);
```

---

## 5. QAction — one action, menu + toolbar + shortcut

**`QAction`** represents something the user can trigger: menu item, toolbar button, or context menu entry. Benefits:

- **Same object** in menu and toolbar → one place to enable/disable, change text, or connect logic.
- **`setShortcut()`** — standard keys (`QKeySequence::Open`, etc.).
- **`setIcon()`** — shared icon for toolbar and menus.

```cpp
QAction *openAct = new QAction("&Open...", this);
openAct->setShortcut(QKeySequence::Open);
openAct->setStatusTip("Open an existing file");
connect(openAct, &QAction::triggered, this, &MyClass::openFile);
fileMenu->addAction(openAct);
toolbar->addAction(openAct);  // same action
```

Avoid creating **duplicate** actions for “New” in the menu and again in the toolbar unless they are truly different behaviors.

---

## 6. Event handling

### Event system overview

Qt packages user input and system notifications as **`QEvent`** subclasses (`QMouseEvent`, `QKeyEvent`, etc.). Events are sent to widgets; you can:

1. **Handle in virtual functions** (see below).
2. **Use signals/slots** for high-level behavior (preferred when available, e.g. button **`clicked()`**).

### `event()` — central dispatcher

Override **`bool QWidget::event(QEvent *e)`** to catch events before type-specific handlers, or to handle custom event types. Usually call the base implementation for unhandled cases:

```cpp
bool MyWidget::event(QEvent *e)
{
    if (e->type() == QEvent::ToolTip) {
        // custom tooltip logic
        return true;  // event handled
    }
    return QWidget::event(e);
}
```

### Specific handlers (common overrides)

| Override | When it runs |
|----------|----------------|
| **`mousePressEvent`** | Mouse button pressed inside the widget. |
| **`keyPressEvent`** | Key pressed while widget has **keyboard focus** (`setFocus()`, `setFocusPolicy()`). |
| **`paintEvent`** | Widget must redraw; use **`QPainter`** only here (or in paint delegated to items). |
| **`resizeEvent`** | Size changed; good for recomputing layout-dependent data. |
| **`closeEvent`** | Window close requested; can **`ignore()`** to cancel (e.g. “Save changes?”). |

Returning after handling is implicit in these `*Event` overrides; the event’s **`accept()`** / **`ignore()`** matters especially for **`closeEvent`**.

---

## 7. Best practices (summary)

1. **`QMainWindow`**: always **`setCentralWidget(...)`** with a real widget (or a container with a layout).
2. **Menus and toolbars**: reuse **`QAction`** instances for consistency and simpler state management.
3. **Buttons and similar controls**: prefer **`connect(..., SIGNAL/SIGNAL or pointer syntax)`** to **`clicked()`**, **`toggled()`**, etc., instead of overriding **`mousePressEvent`** for a `QPushButton`.
4. **Painting**: do drawing in **`paintEvent`** (or delegate to **`QStyle`** / views); avoid drawing from random functions without **`update()`** / **`repaint()`**.
5. **One `QApplication`**, **`app.exec()`** at the end of `main()` for GUI apps.

---

## Examples in this chapter

| Folder | Purpose |
|--------|---------|
| `examples/01_main_window/` | `QMainWindow`, menus, toolbar, status bar, `QTextEdit` as central widget. |
| `examples/02_widgets_showcase/` | Single-file demo of common widgets and layouts; slider → progress bar. |
| `examples/03_event_handling/` | Custom `QWidget` overriding mouse, keyboard, paint, and close events. |

### Build (qmake)

From an example directory:

```bash
qmake
make        # or nmake / jom on Windows MSVC, mingw32-make with MinGW
```

Or open the `.pro` file in **Qt Creator** and build the kit that matches your Qt 5.15 install.

---

## What’s next

Later chapters typically cover **layouts in depth**, **dialogs**, **resources**, **Model/View**, and **threads** — still using the same event loop and widget concepts from this chapter.
