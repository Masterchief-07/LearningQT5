import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Controls.Material 2.15
import QtQuick.Layouts 1.15

ApplicationWindow {
    id: win
    visible: true
    width: 480
    height: 560
    title: qsTr("Material theming")

    // Palette enums mapped to ComboBox indices (runtime overrides qtquickcontrols2.conf).
    readonly property var accentPalette: [
        Material.Red, Material.Pink, Material.Purple, Material.DeepPurple,
        Material.Indigo, Material.Blue, Material.LightBlue, Material.Cyan,
        Material.Teal, Material.Green, Material.LightGreen, Material.Lime,
        Material.Yellow, Material.Amber, Material.Orange, Material.DeepOrange,
        Material.Brown, Material.Grey, Material.BlueGrey
    ]

    Material.theme: darkSwitch.checked ? Material.Dark : Material.Light
    Material.accent: accentPalette[accentCombo.currentIndex]
    Material.primary: Material.Indigo

    header: ToolBar {
        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 8
            anchors.rightMargin: 8
            spacing: 12

            Label {
                text: qsTr("Theme")
                font.bold: true
            }
            Switch {
                id: darkSwitch
                text: qsTr("Dark")
            }
            Label { text: qsTr("Accent") }
            ComboBox {
                id: accentCombo
                Layout.preferredWidth: 140
                model: [
                    "Red", "Pink", "Purple", "DeepPurple",
                    "Indigo", "Blue", "LightBlue", "Cyan",
                    "Teal", "Green", "LightGreen", "Lime",
                    "Yellow", "Amber", "Orange", "DeepOrange",
                    "Brown", "Grey", "BlueGrey"
                ]
                currentIndex: 8 // Teal — matches default conf accent
            }
            Item { Layout.fillWidth: true }
        }
    }

    Pane {
        anchors.fill: parent
        anchors.margins: 12

        ColumnLayout {
            anchors.fill: parent
            spacing: 14

            Label {
                text: qsTr("Same controls, different Material surface / accent.")
                wrapMode: Text.WordWrap
                Layout.fillWidth: true
            }

            RowLayout {
                spacing: 10
                Button { text: qsTr("Primary"); highlighted: true }
                Button { text: qsTr("Flat"); flat: true }
                ToolButton { text: qsTr("Tool") }
            }

            TextField {
                Layout.fillWidth: true
                placeholderText: qsTr("TextField placeholder")
                text: qsTr("Sample text")
            }

            RowLayout {
                Label { text: qsTr("Slider") }
                Slider {
                    id: demoSlider
                    Layout.fillWidth: true
                    from: 0
                    to: 100
                    value: 35
                }
            }

            ProgressBar {
                Layout.fillWidth: true
                value: demoSlider.value / demoSlider.to
            }

            RowLayout {
                CheckBox { text: qsTr("Option A"); checked: true }
                Switch { text: qsTr("Toggle") }
            }

            ComboBox {
                Layout.fillWidth: true
                model: [qsTr("One"), qsTr("Two"), qsTr("Three")]
                currentIndex: 1
            }

            BusyIndicator {
                running: true
                Layout.alignment: Qt.AlignHCenter
            }
        }
    }
}
