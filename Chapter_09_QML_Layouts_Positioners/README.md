# Chapter 09 — QML Layouts and Positioners

This chapter explains how to **arrange** visual items in Qt Quick. You already place `Rectangle`, `Text`, and other types inside a `Window` or `Item`; here you learn the tools that line them up, grid them, stretch them, and keep them aligned when the window resizes.

**Imports used in this chapter**

- `import QtQuick 2.15` — core types, positioners, anchors
- `import QtQuick.Window 2.15` — `Window`
- `import QtQuick.Layouts 1.15` — `RowLayout`, `ColumnLayout`, `GridLayout` (separate module; see [Qt Quick Layouts](#3-qt-quick-layouts))

---

## 1. Positioner Elements

**Positioners** are QML types that **automatically position** their child items. They do **not** negotiate minimum/preferred sizes the way Qt Quick Layouts do; children keep their own `width` and `height` (or implicit sizes), and the positioner places them in a row, column, grid, or wrapped flow.

All positioners support:

| Property   | Role |
|-----------|------|
| `spacing` | Pixels between **adjacent** items (orientation-dependent). |
| `padding` | Uniform inset on all sides between the positioner’s edge and the laid-out content. |
| `topPadding`, `bottomPadding`, `leftPadding`, `rightPadding` | Per-edge padding (override the uniform `padding` for that edge). |

### Row

Children are placed **horizontally**, left to right (or right to left when `layoutDirection: Qt.RightToLeft`).

```qml
import QtQuick 2.15

Row {
    spacing: 8
    padding: 4

    Rectangle { width: 40; height: 40; color: "#e74c3c" }
    Rectangle { width: 40; height: 40; color: "#2ecc71" }
    Rectangle { width: 40; height: 40; color: "#3498db" }
}
```

### Column

Children are placed **vertically**, top to bottom.

```qml
Column {
    spacing: 6
    padding: 10

    Rectangle { width: 100; height: 30; color: "#9b59b6" }
    Rectangle { width: 100; height: 30; color: "#f39c12" }
}
```

### Grid

Items are placed in a **two-dimensional grid**. Useful properties:

- `rows`, `columns` — limits on grid dimensions (use `-1` for “as many as needed”).
- `rowSpacing`, `columnSpacing` — gaps between cells (or use a single `spacing` for both).
- `flow` — `Grid.LeftToRight` (fill row by row) or `Grid.TopToBottom` (fill column by column).

```qml
Grid {
    columns: 3
    spacing: 5

    Repeater {
        model: 6
        Rectangle {
            width: 50; height: 50
            color: index % 2 ? "#1abc9c" : "#34495e"
        }
    }
}
```

### Flow

Like a `Row`, but when there is **not enough horizontal space**, items **wrap** to the next line. Good for tags, chips, or icon strips.

```qml
Flow {
    width: parent.width
    spacing: 4

    Repeater {
        model: ["A", "B", "C", "D", "E"]
        Rectangle {
            width: label.width + 16; height: 28
            color: "#ecf0f1"; radius: 4
            Text { id: label; anchors.centerIn: parent; text: modelData }
        }
    }
}
```

### Repeater

`Repeater` is **not** a layout by itself; it **instantiates** multiple items from a `model` (number, array, or `ListModel`). It is almost always used **inside** a positioner or layout so the generated items get positioned.

```qml
Column {
    Repeater {
        model: ["First", "Second", "Third"]
        Rectangle {
            width: parent.width
            height: 36
            color: "#dfe6e9"
            Text { anchors.centerIn: parent; text: modelData }
        }
    }
}
```

Inside `Repeater`, you get `index` and `modelData` (for simple models).

---

## 2. Anchors System

**Anchors** are the most common way to position an item **relative to its parent** (or to a **sibling**). They set geometry from **edges and centers**, which is usually **clearer and more efficient** than binding `x`, `y`, `width`, and `height` in ways that depend on the parent’s size.

### Common patterns

**Fill the parent** (respecting optional margins via `anchors.margins` or individual `*Margin` properties):

```qml
Rectangle {
    anchors.fill: parent
    anchors.margins: 8
    color: "lightgray"
}
```

**Center in the parent:**

```qml
Rectangle {
    anchors.centerIn: parent
    width: 120; height: 80
    color: "steelblue"
}
```

**Individual anchors** — pin edges to the parent (or another item):

```qml
Rectangle {
    anchors.left: parent.left
    anchors.right: parent.right
    anchors.top: parent.top
    height: 48
    color: "#2c3e50"
}
```

**Margins:**

```qml
Item {
    anchors.fill: parent
    Rectangle {
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.right: parent.right
        anchors.bottom: parent.verticalCenter
        anchors.margins: 12
        anchors.bottomMargin: 6   // override bottom side only
        color: "#eee"
    }
}
```

### Baseline anchor

For **text alignment**, `baseline` aligns the text baselines of two `Text` items (or items that expose a baseline). Handy for labels next to controls.

```qml
Row {
    Text { id: t1; text: "Label"; font.pixelSize: 18 }
    Text {
        text: "Value"
        font.pixelSize: 14
        anchors.baseline: t1.baseline
    }
}
```

### Rules and pitfalls

1. **No anchoring to a sibling’s children** — Anchor lines must target the **parent**, a **sibling**, or in some cases `undefined` to un-anchor. You cannot anchor to arbitrary nested items inside a sibling (design keeps the anchor graph simple).

2. **No circular dependencies** — For example, if item A’s right depends on B’s left and B’s left depends on A’s right, the engine cannot solve a unique geometry. Qt Quick will warn at runtime; refactor using a single chain or use layouts.

3. **Efficiency** — Anchors are implemented with a dedicated layout pass. **Bindings** on `x`/`y`/`width`/`height` that repeatedly read parent dimensions can cause more binding churn. Prefer anchors for “stick to edges / center / fill” patterns.

4. **One anchor target per line** — Each anchor property is set once; conflicting anchors (e.g. both `left` and `horizontalCenter` to the same parent without width) need care so the item’s size is defined.

---

## 3. Qt Quick Layouts

Import:

```qml
import QtQuick.Layouts 1.15
```

**Layouts** (`RowLayout`, `ColumnLayout`, `GridLayout`) **distribute space** among children. Unlike pure positioners, they use **attached properties** on children (`Layout.fillWidth`, etc.) so items can **grow, shrink, and honor min/max/preferred** sizes when the window resizes.

### RowLayout and ColumnLayout

```qml
RowLayout {
    anchors.fill: parent
    spacing: 8

    Rectangle {
        Layout.preferredWidth: 80
        Layout.preferredHeight: 40
        Layout.fillWidth: false
        color: "#e67e22"
    }
    Rectangle {
        Layout.fillWidth: true
        Layout.fillHeight: true
        Layout.minimumWidth: 50
        color: "#27ae60"
    }
}
```

### GridLayout

Children can span cells with `Layout.rowSpan` and `Layout.columnSpan`. Use `Layout.row` and `Layout.column` for explicit placement (optional if order is enough).

```qml
GridLayout {
    anchors.fill: parent
    columns: 2

    Rectangle { Layout.rowSpan: 2; Layout.fillHeight: true; color: "#8e44ad" }
    Rectangle { Layout.fillWidth: true; color: "#bdc3c7" }
    Rectangle { Layout.fillWidth: true; color: "#95a5a6" }
}
```

### Attached properties reference

| Property | Meaning |
|----------|---------|
| `Layout.fillWidth` / `Layout.fillHeight` | If `true`, item may **expand** in that direction to absorb extra space. |
| `Layout.preferredWidth` / `Layout.preferredHeight` | Ideal size when space allows. |
| `Layout.minimumWidth` / `Layout.minimumHeight` | Floor for shrinking. |
| `Layout.maximumWidth` / `Layout.maximumHeight` | Ceiling for growing. |
| `Layout.alignment` | `Qt.AlignHCenter`, `Qt.AlignVCenter`, etc., within the cell. |
| `Layout.row` / `Layout.column` | Cell index in `GridLayout`. |
| `Layout.rowSpan` / `Layout.columnSpan` | Cell span in `GridLayout`. |

### Difference from positioners

| | Positioners (Row, Column, Grid, Flow) | Layouts (RowLayout, …) |
|---|----------------------------------------|-------------------------|
| Sizing | Children use fixed or implicit size; little redistribution | Children can **share** extra/missing space |
| Resize | You often bind widths manually for responsiveness | `fillWidth` / `fillHeight` / min / max handle it |
| Module | `QtQuick` | `QtQuick.Layouts` |

---

## 4. When to Use What

- **Anchors** — Default for “this bar is at the top”, “this panel fills the rest”, “center this dialog”. Use for **static relationships** to parent or siblings.

- **Positioners (Row / Column / …)** — Quick **stacks** of similar-sized items, prototypes, or when you do **not** need weighted resizing. Very readable for short lists.

- **Layouts (RowLayout / ColumnLayout / GridLayout)** — **Responsive** toolbars, forms, and split views where some regions must **grow** with the window. Prefer these when resize behavior is important.

---

## 5. Best Practices

1. **Prefer anchors** for pinning to parent edges and centers; avoid redundant `width: parent.width` bindings when `anchors.left` + `anchors.right` expresses the same thing.

2. **Use Layouts for responsive designs** so min/preferred/max and `fillWidth`/`fillHeight` encode your intent in one place.

3. **Avoid mixing anchors and Layouts on the same item** — An item should either participate in a layout (as a direct child of `RowLayout` etc.) **or** use anchors to its parent, not both in conflicting ways. Parent can use anchors; child inside a `RowLayout` uses `Layout.*` only.

4. **Use `Repeater`** for dynamic lists from models instead of duplicating QML or creating items only from C++ when a declarative model is enough.

5. **Watch circular anchors** — If geometry warnings appear, draw a small diagram of what depends on what and break the cycle (often by fixing one item’s `width`/`height` or switching to a layout).

---

## Examples in This Chapter

| Example | Directory | What it shows |
|---------|-----------|----------------|
| 01 | `examples/01_positioners/` | Row, Column, Grid, Flow, Repeater with colored rectangles |
| 02 | `examples/02_anchors/` | App-like shell: header, footer, sidebar, content, margins, centered items |
| 03 | `examples/03_layouts/` | RowLayout, ColumnLayout, GridLayout with `Layout.*` and window resize |

### Building

From an example folder:

```bash
qmake
nmake          # MSVC, or mingw32-make, or make
```

Or open the `.pro` file in Qt Creator and run.

**Note:** The layouts example requires the **Qt Quick Layouts** module. The project file uses `QT += quick quicklayouts`.

---

## Summary

- **Positioners** line up children with `spacing` and `padding`; **`Repeater`** creates many children from a model.
- **Anchors** express placement relative to parent/sibling edges and centers; know the rules against cycles and odd targets.
- **Qt Quick Layouts** add **resize-aware** behavior via **`Layout.*`** attached properties.
- Choose **anchors** for framing, **positioners** for simple stacks, **layouts** when the window size should drive control sizes.

Next chapter: **Qt Quick Controls 2** — ready-made buttons, sliders, and application windows built on these layout ideas.
