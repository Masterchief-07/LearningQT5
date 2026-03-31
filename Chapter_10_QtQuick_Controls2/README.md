# Chapter 10: Qt Quick Controls 2

This chapter introduces **Qt Quick Controls 2** — the standard library of ready-made UI controls for QML. You will learn the main window type, the most common controls, navigation with pages, theming (Material, Universal, Default), and how to customize controls without rebuilding everything from scratch.

---

## 1. What are Qt Quick Controls 2?

**Qt Quick Controls 2** is a set of lightweight, styled controls designed for touch and desktop. They live in the `QtQuick.Controls` QML module and are the recommended way to build full applications in QML (they **replaced** the older *Qt Quick Controls 1*, which had a different architecture and is obsolete for new projects).

- **Import for Qt 5.15:**

```qml
import QtQuick 2.15
import QtQuick.Controls 2.15
```

- **Why use Controls 2?** Consistent behavior, built-in focus/keyboard navigation, styles (Material, Universal, Fusion-style default), and less boilerplate than hand-rolling every button and text field.

- **Companion modules** you will see in real apps:

```qml
import QtQuick.Layouts 1.15
import QtQuick.Controls.Material 2.15   // Material-specific attached properties
import QtQuick.Controls.Universal 2.15   // Universal (Windows) style extras
```

---

## 2. ApplicationWindow

For Controls 2 applications, the root window type is **`ApplicationWindow`**, not plain `Window` from `QtQuick.Window`. `ApplicationWindow` adds areas for chrome and content that controls expect.

**Common properties:**

| Property   | Role |
|-----------|------|
| `title`   | Window title (taskbar / title bar). |
| `width`, `height` | Client size. |
| `visible` | Show the window (`true` after setup). |

**Special content areas** (each accepts one visual item, often a `ToolBar`, `MenuBar`, or `TabBar`):

- **`header`** — top bar (e.g. tool bar or custom title row).
- **`footer`** — bottom bar (e.g. tab bar, status strip).
- **`menuBar`** — platform-style menu bar where supported.

**Minimal example:**

```qml
import QtQuick 2.15
import QtQuick.Controls 2.15

ApplicationWindow {
    visible: true
    width: 480
    height: 320
    title: qsTr("My App")

    menuBar: MenuBar {
        Menu {
            title: qsTr("File")
            Action { text: qsTr("Quit"); onTriggered: Qt.quit() }
        }
    }

    header: ToolBar {
        Label { text: qsTr("Toolbar") }
    }

    footer: Label {
        horizontalAlignment: Text.AlignHCenter
        text: qsTr("Footer")
    }

    Label {
        anchors.centerIn: parent
        text: qsTr("Content")
    }
}
```

---

## 3. Common Controls (with QML snippets)

Below, each snippet assumes:

```qml
import QtQuick 2.15
import QtQuick.Controls 2.15
```

### 3.1 Button, RoundButton, ToolButton

**`Button`** — standard push button. **`RoundButton`** — circular variant (icons). **`ToolButton`** — compact, for toolbars.

```qml
Row {
    spacing: 8
    Button {
        text: qsTr("OK")
        onClicked: console.log("clicked")
    }
    RoundButton {
        text: "＋"
        radius: width / 2
    }
    ToolButton {
        text: qsTr("Save")
    }
}
```

### 3.2 Label

**`Label`** is preferred over raw `Text` in Controls 2 apps: it picks up **theme fonts and colors** from the active style.

```qml
Label {
    text: qsTr("Username")
    font.bold: true
}
```

### 3.3 TextField, TextArea

**`TextField`** — single-line input. **`TextArea`** — multi-line.

```qml
Column {
    spacing: 6
    TextField {
        placeholderText: qsTr("Email")
        inputMethodHints: Qt.ImhEmailCharactersOnly
    }
    TextArea {
        placeholderText: qsTr("Notes")
        height: 120
    }
}
```

### 3.4 CheckBox, RadioButton, Switch

```qml
Column {
    spacing: 8
    CheckBox { text: qsTr("Subscribe to newsletter") }
    RadioButton { text: qsTr("Option A") }
    RadioButton { text: qsTr("Option B") }
    Switch { text: qsTr("Dark mode") }
}
```

*(For mutually exclusive radio buttons, use **`ButtonGroup`** — see §5 and the form example.)*

### 3.5 ComboBox

Dropdown list; `model` can be a list of strings or a QAbstractItemModel from C++.

```qml
ComboBox {
    model: [qsTr("Small"), qsTr("Medium"), qsTr("Large")]
    currentIndex: 1
}
```

### 3.6 Slider, RangeSlider, Dial

```qml
Column {
    spacing: 12
    Slider {
        from: 0
        to: 100
        value: 50
    }
    RangeSlider {
        from: 0
        to: 100
        first.value: 25
        second.value: 75
    }
    Dial {
        from: 0
        to: 10
        stepSize: 1
    }
}
```

### 3.7 SpinBox

Numeric field with up/down buttons; `editable` allows typing.

```qml
SpinBox {
    from: 0
    to: 120
    value: 18
    editable: true
}
```

### 3.8 ProgressBar, BusyIndicator

```qml
Column {
    spacing: 12
    ProgressBar { value: 0.6 }   // 0..1
    BusyIndicator { running: true }
}
```

### 3.9 ToolBar, TabBar, TabButton

```qml
ToolBar {
    Row {
        anchors.fill: parent
        spacing: 8
        ToolButton { text: qsTr("Back") }
        ToolButton { text: qsTr("Forward") }
    }
}

TabBar {
    id: tabBar
    TabButton { text: qsTr("Home") }
    TabButton { text: qsTr("Settings") }
}
```

### 3.10 Drawer, SwipeView, StackView

**`Drawer`** — slide-over panel (often for navigation). **`SwipeView`** — paged content with swipe gestures. **`StackView`** — stack of items with push/pop (see §4).

```qml
Drawer {
    id: drawer
    width: parent.width * 0.33
    height: parent.height
    Column {
        Label { text: qsTr("Nav item 1") }
        Label { text: qsTr("Nav item 2") }
    }
}

SwipeView {
    width: 200
    height: 120
    Item { Label { text: qsTr("Page 1"); anchors.centerIn: parent } }
    Item { Label { text: qsTr("Page 2"); anchors.centerIn: parent } }
}
```

### 3.11 Popup, Dialog

**`Popup`** — overlay (modal or not). **`Dialog`** — popup with standard buttons and layout hints.

```qml
Popup {
    id: popup
    x: parent.width / 2 - width / 2
    y: parent.height / 2 - height / 2
    width: 200
    height: 100
    modal: true
    focus: true
    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
    contentItem: Label { text: qsTr("Hello from Popup") }
}

Dialog {
    id: dialog
    title: qsTr("Confirm")
    standardButtons: Dialog.Ok | Dialog.Cancel
    Label { text: qsTr("Proceed?") }
}
```

### 3.12 ScrollView, GroupBox, Frame, Pane

**`ScrollView`** — scrollable child. **`GroupBox`** — titled grouping. **`Frame`** — bordered container. **`Pane`** — padded “card” area (style-dependent).

```qml
ScrollView {
    width: 200
    height: 150
    Label {
        width: 180
        wrapMode: Text.WordWrap
        text: "Long text...".repeat(20)
    }
}

GroupBox {
    title: qsTr("Account")
    Column {
        TextField { placeholderText: qsTr("Login") }
    }
}

Frame {
    padding: 12
    Label { text: qsTr("Inside frame") }
}

Pane {
    width: 200
    Label { text: qsTr("Inside pane") }
}
```

---

## 4. Page and StackView — navigation pattern

**`Page`** is a convenience container (header, content) often used with **`StackView`**: you **push** new pages onto the stack and **pop** to go back.

```qml
import QtQuick 2.15
import QtQuick.Controls 2.15

ApplicationWindow {
    visible: true
    width: 400
    height: 300
    title: qsTr("StackView demo")

    StackView {
        id: stack
        anchors.fill: parent
        initialItem: pageA
    }

    Component {
        id: pageA
        Page {
            header: ToolBar {
                ToolButton {
                    text: qsTr("Next")
                    onClicked: stack.push(pageB)
                }
            }
            Label { text: qsTr("Page A"); anchors.centerIn: parent }
        }
    }

    Component {
        id: pageB
        Page {
            header: ToolBar {
                ToolButton {
                    text: qsTr("Back")
                    onClicked: stack.pop()
                }
            }
            Label { text: qsTr("Page B"); anchors.centerIn: parent }
        }
    }
}
```

- **`stack.push(item)`** — navigate forward (can pass properties).
- **`stack.pop()`** — return to previous item.
- Use **`StackView.push()`** with a `Component` or URL for lazy creation.

---

## 5. Theming: Material, Universal, Default

Controls 2 can use different **styles**:

| Style       | Look & feel |
|------------|-------------|
| **Default** | Fusion-like baseline; good generic desktop look. |
| **Material** | Google Material Design. |
| **Universal** | Microsoft Universal Windows Platform aesthetic. |

### 5.1 Set style in C++

```cpp
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QtQuickControls2/QQuickStyle>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    QQuickStyle::setStyle("Material");  // or "Universal", "Default"

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/main.qml")));
    return app.exec();
}
```

**Project file:** add the module so the linker sees the style API:

```pro
QT += quick quickcontrols2
```

### 5.2 Environment variable

Before starting the app:

```bash
# Windows (cmd)
set QT_QUICK_CONTROLS_STYLE=Material

# Windows (PowerShell)
$env:QT_QUICK_CONTROLS_STYLE = "Material"

# Linux / macOS
export QT_QUICK_CONTROLS_STYLE=Material
```

### 5.3 Configuration file `qtquickcontrols2.conf`

Place **`qtquickcontrols2.conf`** next to the executable, or embed it in resources as **`:/qtquickcontrols2.conf`**.

```ini
[General]
Style=Material

[Material]
Theme=Light
Accent=Teal
Primary=BlueGrey
```

Runtime QML can still override many Material colors using attached properties (see below).

### 5.4 Material theme customization in QML

```qml
import QtQuick.Controls 2.15
import QtQuick.Controls.Material 2.15

ApplicationWindow {
    visible: true
    Material.theme: Material.Dark
    Material.accent: Material.Pink
    Material.primary: Material.Indigo
}
```

- **`Material.theme`**: `Material.Light` or `Material.Dark`.
- **`Material.accent`**, **`Material.primary`**: palette roles for highlights and main chrome.

---

## 6. Customizing controls: `contentItem` and `background`

Styled controls are built from templates: **`background`** is the shape under the control, **`contentItem`** is the interactive/visual content (text, icon, handle). Replacing them lets you restyle while keeping behavior (clicks, focus, accessibility).

**Example — custom `Button` look:**

```qml
import QtQuick 2.15
import QtQuick.Controls 2.15

Button {
    id: control
    text: qsTr("Go")

    background: Rectangle {
        implicitWidth: 100
        implicitHeight: 40
        opacity: enabled ? 1 : 0.3
        color: control.down ? "#2a6" : "#3c8"
        border.color: "#1a5"
        radius: 8
    }

    contentItem: Text {
        text: control.text
        font: control.font
        opacity: enabled ? 1 : 0.3
        color: "white"
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        elide: Text.ElideRight
    }
}
```

**Guidelines:**

- Keep **`implicitWidth` / `implicitHeight`** on `background` (or the control) so layouts work.
- Forward **`enabled`**, **`down`**, **`hovered`** (where available) for visual feedback.
- Prefer customizing **templates** over copying the whole control logic.

---

## 7. Best practices

1. **Use `ApplicationWindow`** as the root for Controls 2 apps so `header`, `footer`, and `menuBar` work as intended — not plain `Window`.
2. **Use `Label`** instead of `Text` for body and captions so typography and colors follow the style.
3. **Set a consistent style early** (C++, env var, or `qtquickcontrols2.conf`) before loading QML, so the whole tree initializes with one theme.
4. **Customize via `contentItem` and `background`** when you need a branded look; avoid reimplementing buttons and sliders from scratch unless you have special requirements.
5. **Use `ButtonGroup`** for exclusive `RadioButton` groups instead of ad-hoc property juggling.

---

## Examples in this chapter

| Example | Path | What it shows |
|--------|------|----------------|
| Controls showcase | `examples/01_controls_showcase/` | `TabBar` + `SwipeView`, many control types on separate tabs. |
| Form + validation | `examples/02_form_example/` | Registration-style form: `TextField`, `ComboBox`, `SpinBox`, `CheckBox`, `RadioButton` + `ButtonGroup`, `TextArea`, submit + validation. |
| Theming | `examples/03_theming/` | Material style via `qtquickcontrols2.conf`, light/dark toggle, accent picker, same controls under different theme settings. |

### Build and run

```bash
cd Chapter_10_QtQuick_Controls2/examples/01_controls_showcase
qmake
nmake          # MSVC, or mingw32-make / make
release\controls_showcase.exe
```

Or open the `.pro` file in **Qt Creator** and run.

---

## What’s next?

Chapter 11 connects C++ and QML (context properties, registered types, exposing models). You will combine the UI patterns from this chapter with real application logic and data from C++.
