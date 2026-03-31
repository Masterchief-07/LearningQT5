# Chapter 07 — QML Basics

This chapter introduces **QML** (Qt Modeling Language): a **declarative** way to describe user interfaces that scale smoothly across resolutions and integrates naturally with **JavaScript** for light logic. You will run your first **Qt Quick** application from C++, learn core syntax, **property bindings**, **signal handlers**, and habits that keep QML maintainable.

---

## 1. What is QML?

**QML** is a **declarative language** for designing UIs. You write **what** the interface should look like and **how** properties relate to each other; the runtime figures out **when** to update the scene.

Three pieces work together:

| Piece | Role |
|--------|------|
| **QML** | The **language**: files (`.qml`) with object trees, properties, bindings, and signal handler names. |
| **Qt Quick** | The **framework**: QML **types** such as `Rectangle`, `Text`, `MouseArea`, modules like `QtQuick`, `QtQuick.Window`, and the scene graph that renders them. |
| **JavaScript** | **Logic** inside QML: inline expressions, `function` blocks, and optional `.js` files for shared scripts. |

**Mental model:** QML describes the UI tree; Qt Quick supplies the built-in types and rendering; JavaScript fills in small calculations and event reactions. Heavy lifting (threads, filesystem, databases) still belongs in **C++** and is exposed to QML in later chapters.

---

## 2. Declarative vs Imperative

### Imperative (typical Qt Widgets)

You often **construct** widgets and **call methods** step by step:

```cpp
auto *label = new QLabel("Hello");
label->setAlignment(Qt::AlignCenter);
layout->addWidget(label);
```

The **order of calls** matters; you are describing **how** to build the UI.

### Declarative (QML)

You declare a **tree of objects** and **relationships**:

```qml
import QtQuick 2.15

Rectangle {
    width: 200
    height: 100
    color: "steelblue"

    Text {
        anchors.centerIn: parent
        text: "Hello"
    }
}
```

You describe **what** exists and **what** is true (size, color, anchoring). The engine maintains consistency when sizes or state change—especially when you use **property bindings** (see below).

**Contrast:** Widgets are excellent for classic desktop forms and heavy integration with native styling. **Qt Quick** shines for fluid, animated, resolution-independent UIs and rapid iteration on layout. Many products use **both** (e.g., Quick for a main view, widgets for dialogs).

---

## 3. QML Engine: Loading QML from C++

QML runs inside a **QML engine** that parses documents, creates objects, evaluates bindings, and connects signals.

### `QQmlEngine`

**`QQmlEngine`** is the core engine: component loading, context, import paths. Lower-level APIs use it when you embed QML into an existing scene or manage multiple roots yourself.

### `QQmlApplicationEngine`

**`QQmlApplicationEngine`** is the usual choice for a **standalone Qt Quick application**. It is a thin convenience over `QQmlEngine` that:

- Loads a root QML document (often a `Window` or `ApplicationWindow`).
- Connects **quit** requests from QML to the application.

Typical **main.cpp** for a minimal app:

```cpp
#include <QGuiApplication>
#include <QQmlApplicationEngine>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/main.qml")));

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
```

**Notes:**

- Use **`QGuiApplication`**, not `QApplication`, when you do **not** need the Qt Widgets event loop for the main UI (Qt Quick uses the GPU-oriented scene graph).
- **`qrc:/main.qml`** means the file is embedded via the **Qt Resource System** (`.qrc` → compiled into the binary). You can also load from disk with `QUrl::fromLocalFile(...)`.
- If loading fails (bad path, syntax error), **`rootObjects()`** may be empty—always check in real apps and log **`engine.objectCreationErrors()`** for diagnostics.

---

## 4. QML Syntax Basics

### Object declarations

Every visual (or non-visual) item is an **instance** of a **type**, written as **`TypeName { ... }`**:

```qml
Rectangle {
    width: 100
    height: 50
}
```

Types come from **`import`** statements (e.g., `import QtQuick 2.15`).

### Properties

Properties are written **`name: value`** inside the braces:

```qml
Text {
    text: "Title"
    font.pixelSize: 18
    color: "#333333"
}
```

Nested names like **`font.pixelSize`** set properties on **sub-objects** (here, the `font` group).

### Nested objects (children)

Objects nested in braces become **children** in the scene tree (parent–child hierarchy):

```qml
Item {
    width: 300
    height: 200

    Rectangle {
        anchors.fill: parent
        color: "lightgray"
    }
}
```

### The `id` property

**`id`** is a special identifier **unique within a single file**:

- Must begin with a **lowercase** letter (convention enforced for `id`).
- Lets sibling objects refer to each other: `width: otherId.width`.

```qml
Item {
    id: root
    width: 400
    height: 300

    Rectangle {
        width: root.width / 2
        height: root.height
    }
}
```

Prefer **`root`** for the top-level item; avoid assigning an `id` to every child (see Best Practices).

### Comments

- **Line comment:** `// like C++`
- **Block comment:** `/* ... */`

```qml
// Single-line

/*
   Multi-line
   comment
*/
```

---

## 5. Basic QML Types (Qt Quick)

### `Item`

**`Item`** is the **invisible** base type: has `x`, `y`, `width`, `height`, `opacity`, `anchors`, and children—but **no default painting**. Use it to **group** or **layout** other elements.

```qml
Item {
    id: group
    width: 200
    height: 100
    // Children only; no rectangle fill by default
}
```

### `Rectangle`

**`Rectangle`** fills an axis-aligned rect: **`color`**, optional **`border`** (width + color), **`radius`** for rounded corners.

```qml
Rectangle {
    width: 120
    height: 80
    color: "#2ecc71"
    radius: 12
    border.width: 2
    border.color: "#27ae60"
}
```

### `Text`

Displays a string: **`text`**, **`font`** (family, pixelSize, bold, etc.), **`color`**, **`elide`** (e.g., `Text.ElideRight` when width is constrained), **`wrapMode`** (e.g., `Text.WordWrap`).

```qml
Text {
    width: 180
    text: "A very long string that should wrap or elide depending on settings."
    wrapMode: Text.WordWrap
    font.pixelSize: 14
    color: "white"
    elide: Text.ElideNone
}
```

### `Image`

Loads a pixmap: **`source`** (URL, `qrc:/...`, `file://...`, or data URL), **`fillMode`** (`Image.PreserveAspectFit`, `Image.Stretch`, `Image.Tile`, etc.).

```qml
Image {
    width: 64
    height: 64
    fillMode: Image.PreserveAspectFit
    source: "qrc:/images/icon.png"
}
```

If the file is missing, watch the console for errors; for learning, a **data URL** or a **commented** `source` with instructions to add the file to `.qrc` is fine.

### `MouseArea`

Invisible hit-testing over its geometry: **`onClicked`**, **`onPressed`**, **`onReleased`**, **`containsMouse`** (with **`hoverEnabled: true`**).

```qml
Rectangle {
    width: 100
    height: 40
    color: mouseArea.pressed ? "gray" : "lightgray"

    MouseArea {
        id: mouseArea
        anchors.fill: parent
        hoverEnabled: true
        onClicked: console.log("clicked")
        onPressed: { }
        onReleased: { }
    }
}
```

---

## 6. Property Bindings

**Bindings** are QML’s standout feature: when one property **depends** on an expression involving other properties, the engine **re-evaluates** the expression whenever those dependencies change.

```qml
Rectangle {
    width: parent.width / 2
    height: parent.height
}
```

Here, **`width`** and **`height`** stay in sync with **`parent`** automatically.

### Binding vs assignment

- **Binding:** `width: someItem.width` — updates when `someItem.width` changes.
- **Breaking the binding:** In **JavaScript blocks**, **`=`** assigns a **one-time** value and **removes** the binding for that property.

```qml
// Later, inside a handler:
// rectangle.width = 100;  // imperative; breaks binding on width
```

To **restore** a binding from imperative code you use special APIs (e.g., `Binding` type or `Qt.binding()` in Qt Quick)—by default, prefer **declarative** bindings and drive changes through **properties** that bindings already reference.

**Best practice:** Encode relationships as bindings (`x: parent.width - width`) instead of updating geometry in many handlers.

---

## 7. Signal Handlers

QML connects to signals with **`on<Signal>`** handlers, where the signal name is **capitalized after `on`**.

Built-in examples:

- **`MouseArea.onClicked`**
- **`Component.onCompleted`** (when object tree is ready)
- Property change signals: **`onWidthChanged`**, **`onTextChanged`**, etc.

```qml
Rectangle {
    width: 100
    height: 50
    onWidthChanged: console.log("new width:", width)
}
```

**Custom signals** (on types you define in later chapters) follow the same pattern: signal **`colorPicked(color c)`** → handler **`onColorPicked`**.

---

## 8. JavaScript in QML

- **Inline expressions** in property positions are JavaScript: `color: mouse.pressed ? "red" : "blue"`.
- **Function bodies** use **`function name() { ... }`** or anonymous functions in handlers.
- **Import `.js` files** with **`import "logic.js" as Logic`** (Qt 5.15) and call **`Logic.myFunction()`**.

Keep scripts **short**; long algorithms and I/O belong in C++ for clarity and performance.

```qml
import QtQuick 2.15

Item {
    property int counter: 0

    function increment() {
        counter += 1
    }

    MouseArea {
        anchors.fill: parent
        onClicked: increment()
    }
}
```

---

## 9. Best Practices

1. **Prefer property bindings** over imperative width/height/color updates scattered across handlers.
2. **Keep JavaScript minimal**—UI state as `property` values; bindings read those properties.
3. **Use `id` sparingly** and only where needed for cross-references; name the root **`root`** consistently.
4. **Structure `.qml` files consistently** for readability:
   - **`id`** first (if any)
   - **Custom `property` declarations**
   - **Attached properties / group properties** that configure the item
   - **Signal handlers** (e.g., `onCompleted`)
   - **Child objects** last

Example layout:

```qml
Rectangle {
    id: root
    width: 200
    height: 100
    color: "white"

    property bool active: false

    onActiveChanged: { /* optional */ }

    Rectangle {
        anchors.centerIn: parent
        width: parent.width / 2
        height: parent.height / 2
        color: root.active ? "green" : "gray"
    }
}
```

---

## 10. Examples in This Chapter

| Example | Focus |
|---------|--------|
| **`01_hello_qml`** | Minimal `QQmlApplicationEngine`, `Window`, centered `Rectangle` + `Text`, resources. |
| **`02_basic_shapes`** | Several `Rectangle` and `Text` variants, `Image`, **property bindings** to `parent`. |
| **`03_mouse_interaction`** | `MouseArea`: toggle color, follower rect, click counter, hover/press feedback. |

### Building (command line)

```bash
cd Chapter_07_QML_Basics/examples/01_hello_qml
qmake hello_qml.pro
make   # or nmake / mingw32-make on Windows
```

Run the produced executable from the build directory (or use **Qt Creator** → open the `.pro` file → Run).

### Building `02_basic_shapes` and `03_mouse_interaction`

Use the same steps with **`basic_shapes.pro`** and **`mouse_interaction.pro`** respectively.

---

## 11. What’s Next?

Chapter 08 will build **reusable QML components** (separate files, custom properties, and signals). Chapter 09 dives into **layouts and positioners** (`Row`, `Column`, anchors) in depth—here you already used **`anchors.centerIn`** as a preview.

---

## Quick Reference

- **Engine:** `QQmlApplicationEngine` + `engine.load(QUrl("qrc:/main.qml"))`
- **Syntax:** `Type { id: ...; property: value; ChildType { } }`
- **Bindings:** `width: parent.width / 2` (auto-updates)
- **Handlers:** `onClicked`, `onWidthChanged`, …
- **Logic:** small JS in handlers; prefer bindings and `property` for state
