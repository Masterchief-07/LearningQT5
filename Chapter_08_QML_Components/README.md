# Chapter 08 — QML Components and Properties

This chapter explains how to build **reusable QML components**: custom types with their own properties, signals, and internal structure. You will learn to split UIs into small, testable pieces and to expose a clear **public API** while hiding implementation details.

**Prerequisites:** [Chapter 07 — QML Basics](../Chapter_07_QML_Basics/) (syntax, bindings, basic items).

---

## 1. What Are Components?

A **component** is a reusable building block: a named QML type you can instantiate with `{ }` like built-in types (`Rectangle`, `Text`, …).

In Qt Quick:

- Any **`.qml` file whose name starts with an uppercase letter** is automatically a **QML component type**.
- The file name (without `.qml`) becomes the **type name**. For example, `MyButton.qml` defines the type `MyButton`.

Components let you:

- **Reuse** the same UI pattern in many places.
- **Encapsulate** layout, behavior, and styling in one place.
- **Compose** larger screens from smaller pieces.

---

## 2. Creating a Component

**Steps:**

1. Add a new file next to your `main.qml` (or in an imported folder), e.g. `MyButton.qml`.
2. The **root element** of that file is what gets created when someone writes `MyButton { }`.
3. In another file, use the type by name (no `import` needed if the file sits in the same QML directory / resource prefix as the caller).

**Example — `MyButton.qml` (root is a `Rectangle`):**

```qml
import QtQuick 2.15

Rectangle {
    width: 120
    height: 40
    radius: 8
    color: "#3498db"
}
```

**Usage in `main.qml`:**

```qml
import QtQuick 2.15
import QtQuick.Window 2.15

Window {
    visible: true
    width: 400; height: 300

    MyButton {
        anchors.centerIn: parent
    }
}
```

For `QQmlApplicationEngine` with resources, register both `main.qml` and `MyButton.qml` in the same `.qrc` prefix (e.g. `/`) so the engine can resolve `MyButton`. See **Example 01** in this chapter.

---

## 3. Custom Properties

Use the `property` keyword to add **bindable** values to your component.

**Syntax:**

```qml
property <type> <name>: <defaultValue>
```

**Common types:**

| Type | Example |
|------|---------|
| `int` | `property int count: 0` |
| `real` | `property real opacityLevel: 1.0` |
| `string` | `property string title: "Untitled"` |
| `bool` | `property bool enabled: true` |
| `color` | `property color bg: "#333333"` |
| `url` | `property url iconSource: "qrc:/icons/app.png"` |
| `var` | `property var payload: ({})` — any JavaScript value |
| `list<SomeQmlType>` | `property list<Item> items: [...]` — list of QML objects |

**Read-only properties** (external code cannot assign them):

```qml
readonly property string displayName: firstName + " " + lastName
```

Read-only properties are still updated when their binding dependencies change.

**Example — stylable button:**

```qml
Rectangle {
    id: root

    property string label: "OK"
    property color buttonColor: "#27ae60"
    property color textColor: "white"

    color: buttonColor

    Text {
        anchors.centerIn: parent
        text: root.label
        color: root.textColor
    }
}
```

---

## 4. Property Aliases

An **alias** forwards a property from an **inner object** to the **component root**, so parents can set or bind **nested** properties without knowing internal `id`s.

**Syntax:**

```qml
property alias <name>: <objectId>.<propertyName>
```

**Typical uses:**

- Expose the inner `Text` so callers can set `font.pixelSize`, `elide`, etc.
- Expose `anchors` or `implicitWidth` of a child for layout.

**Example:**

```qml
Rectangle {
    id: root

    property alias caption: label.text

    Text {
        id: label
        text: "Hello"
    }
}
```

Parent QML:

```qml
MyPanel {
    caption: "Settings"
}
```

**Note:** The right-hand side must refer to an **object that exists in the same component** and a **real property** of that object (not another alias chain to nowhere).

---

## 5. Custom Signals

**Declare a signal:**

```qml
signal clicked()
signal valueChanged(int newValue)
signal userSelected(string name, int index)
```

**Emit from inside the component** by **calling** the signal like a function:

```qml
MouseArea {
    anchors.fill: parent
    onClicked: root.clicked()
}
```

**Handle from the parent** with the automatic handler name `on<SignalName>` (first letter of the signal name uppercased, camelCase preserved):

```qml
MyButton {
    onClicked: console.log("Button was clicked")
}
```

For `valueChanged(int newValue)`:

```qml
MySpinner {
    onValueChanged: function(newValue) { ... }
}
```

In Qt 5.15 you can also use the shorter form when you only need parameters:

```qml
onValueChanged: console.log(newValue)
```

Signals are how components report **events** without parents reaching into child `id`s.

---

## 6. Default Property

The **default property** is the property that receives **unnamed children** in QML.

Many types use `default property alias children: someContainer.children` so you can write:

```qml
MyPanel {
    Text { text: "A" }
    Rectangle { color: "red" }
}
```

instead of assigning to a named property.

**Example — forwarding children to a `Column`:**

```qml
Item {
    id: root
    default property alias content: column.data

    Column {
        id: column
        anchors.fill: parent
    }
}
```

Here, any direct children of `MyPanel` become items in the `Column`’s `data` list.

---

## 7. Inline Components (Qt 5.15)

Qt **5.15** introduced **inline components**: types defined **inside** a file without a separate `.qml` file.

**Syntax:**

```qml
component <Name>: <BaseType> {
    // overrides and children
}
```

**Example:**

```qml
import QtQuick 2.15

Item {
    component Badge: Rectangle {
        width: label.width + 12
        height: label.height + 6
        radius: height / 2
        color: "#e74c3c"

        Text {
            id: label
            anchors.centerIn: parent
            text: "New"
            color: "white"
            font.pixelSize: 11
        }
    }

    Badge { anchors.centerIn: parent }
}
```

Inline components are great for **small, local** UI fragments used only in one screen. Shared, app-wide pieces should stay in their own `.qml` files.

---

## 8. Component Scope

Inside a `.qml` file:

- **`id` values** are **local** to that file. They are **not** visible from the parent that instantiates the component.
- **Root `id`** (e.g. `id: root`) is only for **internal** wiring (signals, aliases, sibling references).

**Parent file:**

```qml
MyCard {
    // INVALID: innerTitle is not in scope here
    // innerTitle.text = "x"
}
```

**Correct approach:** expose what parents need via `property`, `property alias`, and `signal`, not by reaching for internal `id`s.

---

## 9. Best Practices

1. **One component per file** (for shared components), file name = type name, uppercase first letter.
2. **Expose only what is needed** — prefer `property` / `property alias` / `signal` over public internal `id`s.
3. **Use signals for events** (`clicked`, `toggled`, `cardClicked`) instead of callbacks stored as `var` when possible.
4. **Document the public API** with comments above properties and signals.
5. **Single responsibility** — one visual/control concern per component; compose larger UIs from smaller ones.

---

## Examples in This Chapter

| Example | Directory | What it demonstrates |
|---------|-----------|----------------------|
| 01 | `examples/01_custom_button/` | Custom properties, alias, signal, `MouseArea`, press feedback |
| 02 | `examples/02_component_properties/` | `StatusCard`, `ToggleSwitch`, animations, **inline `component`** badge |

### Building and running

```bash
cd Chapter_08_QML_Components/examples/01_custom_button
qmake custom_button.pro
make   # or nmake / mingw32-make on Windows
```

Or open the `.pro` file in **Qt Creator** and run.

---

## Quick reference cheat sheet

```qml
// Custom property
property color accent: "steelblue"
readonly property int doubled: base * 2

// Alias
property alias titleText: titleLabel.text

// Signal + emit
signal accepted()
Component.onCompleted: accepted()

// Default property (typical pattern)
default property alias ___children: container.data

// Inline component (Qt 5.15)
component Chip: Rectangle { implicitWidth: 40; implicitHeight: 24; radius: 4 }
```

---

## What’s next?

In **Chapter 09 — QML Layouts & Positioners**, you will arrange components with `Row`, `Column`, `Grid`, anchors, and the Layouts module for responsive UIs.
