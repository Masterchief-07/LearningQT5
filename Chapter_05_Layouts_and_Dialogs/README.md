# Chapter 05 — Layouts and Dialogs

This chapter explains how Qt arranges widgets automatically with **layout managers**, and how to collect input or confirm actions with **dialogs** (built-in and custom). Mastering layouts is what separates fragile, fixed-size UIs from applications that resize cleanly on different screens, DPI settings, and translated text.

---

## 1. Why Layouts?

### Manual positioning: `move()` and `resize()`

You can place widgets with pixel coordinates:

```cpp
QPushButton *btn = new QPushButton("OK", this);
btn->move(10, 10);
btn->resize(80, 30);
```

Problems:

- **Resizing the window** does not move or resize children; empty margins or clipped controls appear.
- **High-DPI displays** and **platform scaling** make hard-coded pixels wrong on many machines.
- **Internationalization (i18n)** changes string lengths; a label that fit in English may overflow in German.
- **Accessibility** (larger fonts) breaks fixed layouts.

### Layout managers

A **layout** is not a visible widget; it is an object that **positions and sizes** child widgets according to rules. When the parent resizes, the layout recomputes geometry. Qt also uses size hints, policies, and stretch factors so widgets cooperate.

**Takeaway:** Prefer layouts for every window and dialog. Reserve manual geometry for specialized cases (e.g., custom painting in `paintEvent`).

---

## 2. `QHBoxLayout` — horizontal arrangement

Widgets are placed in a **row**, left to right (right-to-left locales mirror this).

```cpp
QWidget *page = new QWidget;
QHBoxLayout *layout = new QHBoxLayout(page);

layout->addWidget(new QPushButton("One"));
layout->addWidget(new QPushButton("Two"));
layout->addStretch(1);           // absorbs extra horizontal space
layout->addWidget(new QPushButton("Right"));

// Optional: fixed gap between two items
layout->addSpacing(20);
layout->addWidget(new QLabel("Far right"));
```

- **`addWidget(widget)`** — adds a control; optional stretch factor as second argument.
- **`addStretch(int stretch = 0)`** — elastic empty space; larger stretch values get more of the free space.
- **`addSpacing(int pixels)`** — fixed minimum space before the next item.

Set the layout on the widget with `page->setLayout(layout)` if you did not pass `page` to the `QHBoxLayout` constructor.

---

## 3. `QVBoxLayout` — vertical arrangement

Same API as horizontal, but **top to bottom**:

```cpp
QVBoxLayout *v = new QVBoxLayout;
v->addWidget(new QLabel("Name:"));
v->addWidget(new QLineEdit);
v->addStretch();
v->addWidget(new QPushButton("Submit"));
```

Use **`addStretch()`** to push buttons to the bottom or separate logical groups.

---

## 4. `QGridLayout` — rows and columns

Place widgets in a **grid**. The full signature:

```cpp
// addWidget(widget, row, column, rowSpan, columnSpan, alignment)
QGridLayout *grid = new QGridLayout;
grid->addWidget(btn7, 0, 0);
grid->addWidget(btn8, 0, 1);
grid->addWidget(btn9, 0, 2);
grid->addWidget(btn0, 3, 0, 1, 3);  // one row, three columns wide
```

Omit `rowSpan` / `colSpan` when they are `1`. Use **`setRowStretch`** / **`setColumnStretch`** to distribute extra space.

---

## 5. `QFormLayout` — label–field pairs

Ideal for **settings** and **data entry**: each row is typically a **label** plus an **editor**.

```cpp
QFormLayout *form = new QFormLayout;
form->addRow("&Name:", new QLineEdit);
form->addRow("&Email:", new QLineEdit);
form->addRow("Age:", new QSpinBox);

// Or two-column custom row:
QHBoxLayout *row = new QHBoxLayout;
row->addWidget(new QLineEdit);
row->addWidget(new QPushButton("Browse..."));
form->addRow("File:", row);
```

The **`&` in label text** marks a **mnemonic** (Alt+letter focus) when the label buddy is set; `QFormLayout::addRow` wires buddies for the common cases.

---

## 6. Nested layouts

Complex UIs combine layouts: e.g. a **vertical** outer layout containing a **horizontal** toolbar row and a **grid** of buttons.

```cpp
QVBoxLayout *mainLay = new QVBoxLayout;
QHBoxLayout *toolbar = new QHBoxLayout;
toolbar->addWidget(new QPushButton("New"));
toolbar->addStretch();
mainLay->addLayout(toolbar);
mainLay->addLayout(gridLayout);  // QGridLayout* is a QLayout*
```

You can also put a layout inside another with **`addLayout()`** or by using a **`QWidget`** as a container with its own layout.

---

## 7. Stretch factors and spacers

### `setStretchFactor`

After adding a widget, you can influence how **extra space** is shared:

```cpp
layout->addWidget(editor);
layout->addWidget(sidePanel);
layout->setStretchFactor(editor, 3);
layout->setStretchFactor(sidePanel, 1);
// editor gets 3/4 of extra space, side panel 1/4 (in that dimension)
```

### `QSpacerItem`

For invisible fixed or stretchable gaps without a `QWidget`:

```cpp
QSpacerItem *spacer = new QSpacerItem(40, 20, QSizePolicy::Fixed, QSizePolicy::Minimum);
layout->addItem(spacer);
```

Often **`addStretch()`** is enough; spacers help when you need precise policy behavior.

---

## 8. Size policies — `QSizePolicy`

Each widget has a **size hint** and a **size policy** describing how it wants to grow or shrink.

Common policies:

| Policy | Behavior (simplified) |
|--------|-------------------------|
| **Fixed** | Size is fixed at size hint; does not grow or shrink. |
| **Minimum** | Cannot shrink below size hint; can grow. |
| **Maximum** | Can shrink; cannot grow beyond max. |
| **Preferred** | Default for many widgets; hint is preferred but can grow/shrink. |
| **Expanding** | Eager to take extra space. |
| **MinimumExpanding** | At least size hint; prefers to expand. |

```cpp
editor->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
label->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
```

Combine policies with layouts and stretch factors to get predictable resizing.

---

## 9. `QDialog` — modal vs modeless

### Modal dialog (blocks parent)

```cpp
MyDialog dlg(this);
if (dlg.exec() == QDialog::Accepted) {
    // user clicked OK or equivalent
} else {
    // Rejected or closed
}
```

**`exec()`** runs a **local event loop**; the parent window is typically inactive until the dialog finishes.

### Modeless dialog (non-blocking)

```cpp
MyDialog *dlg = new MyDialog(this);
dlg->setAttribute(Qt::WA_DeleteOnClose);
dlg->show();
// returns immediately; connect to finished(int) or accepted() for results
```

### Closing and result codes

```cpp
void MyDialog::onOkClicked()
{
    accept();   // sets result to QDialog::Accepted, closes dialog
}

void MyDialog::onCancelClicked()
{
    reject();   // QDialog::Rejected
}
```

You can also use **`done(int)`** with a custom result. **`QDialog::Accepted`** and **`QDialog::Rejected`** are the usual values.

---

## 10. Built-in dialogs

### `QMessageBox`

```cpp
QMessageBox::information(this, "Title", "Operation completed.");
QMessageBox::warning(this, "Title", "Disk almost full.");
QMessageBox::critical(this, "Title", "Cannot write file.");

const int ret = QMessageBox::question(
    this,
    "Quit?",
    "Really quit?",
    QMessageBox::Yes | QMessageBox::No,
    QMessageBox::No);
if (ret == QMessageBox::Yes) { /* ... */ }
```

### `QFileDialog`

```cpp
const QString path = QFileDialog::getOpenFileName(
    this,
    "Open Image",
    QDir::homePath(),
    "Images (*.png *.jpg);;All files (*.*)");

const QString savePath = QFileDialog::getSaveFileName(
    this,
    "Save As",
    QDir::homePath(),
    "Text (*.txt)");
```

### `QInputDialog`

```cpp
bool ok = false;
const QString text = QInputDialog::getText(
    this, "Name", "Enter name:", QLineEdit::Normal, QString(), &ok);

int n = QInputDialog::getInt(this, "Count", "Number:", 1, 0, 100, 1, &ok);

const QString choice = QInputDialog::getItem(
    this, "Theme", "Pick:", QStringList() << "Light" << "Dark", 0, false, &ok);
```

### `QColorDialog` and `QFontDialog`

```cpp
const QColor c = QColorDialog::getColor(Qt::white, this, "Pick color");
if (c.isValid()) { /* use c */ }

bool ok = false;
QFont f = QFontDialog::getFont(&ok, QFont("Arial", 12), this);
if (ok) { /* use f */ }
```

These static helpers are convenient; you can also instantiate the dialog classes for more control.

---

## 11. Custom dialogs — subclassing `QDialog`

Subclass **`QDialog`**, build the UI with layouts and widgets in the constructor (or in a `setupUi` method), and expose results via **getters** or **properties**. Use **`QDialogButtonBox`** for standard OK/Cancel placement across platforms.

See the **`examples/02_custom_dialog`** project for a **`LoginDialog`** with username, password, “Remember me”, and button box.

---

## 12. Best practices

1. **Always use layouts** — avoid `move()` / `resize()` for normal child widgets so windows resize and scale correctly.
2. **Use `QFormLayout`** for labeled settings and simple forms — consistent alignment and buddy shortcuts.
3. **Prefer `exec()` for blocking input** — when you need an answer before continuing (e.g., confirm overwrite), a modal dialog with `exec()` keeps the flow clear. For long-lived tool windows, use **`show()`** and signals.
4. **Parent dialogs** — pass **`this`** as parent when the dialog belongs to a window; this improves stacking and behavior on some platforms.
5. **Validate before `accept()`** — disable OK or show inline errors rather than accepting invalid data.

---

## Examples in this chapter

| Example | Path | Description |
|--------|------|-------------|
| Layouts demo | `examples/01_layouts/` | `QTabWidget` with HBox, VBox, Grid, and Form layouts |
| Custom dialog | `examples/02_custom_dialog/` | Main window opens a modal `LoginDialog` and reads values |

### Build (command line)

```bash
cd Chapter_05_Layouts_and_Dialogs/examples/01_layouts
qmake layouts.pro
make    # or nmake / mingw32-make on Windows
```

Open the `.pro` files in **Qt Creator** and run with the green **Run** button.

---

## What’s next

Chapter 06 introduces **model/view** programming: separating data from views using `QAbstractItemModel`, views, and delegates — another step toward scalable UIs.
