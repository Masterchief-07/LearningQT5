import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

ApplicationWindow {
    id: window
    visible: true
    width: 520
    height: 440
    title: qsTr("Controls 2 showcase")

    header: ToolBar {
        Label {
            anchors.left: parent.left
            anchors.leftMargin: 12
            anchors.verticalCenter: parent.verticalCenter
            text: qsTr("Qt Quick Controls 2 — swipe or tap tabs")
            font.bold: true
        }
    }

    SwipeView {
        id: swipeView
        anchors.fill: parent
        clip: true

        onCurrentIndexChanged: tabBar.currentIndex = currentIndex

        // --- Tab 0: Buttons ---
        Page {
            padding: 16
            ScrollView {
                anchors.fill: parent
                ColumnLayout {
                    width: swipeView.width - 32
                    spacing: 16

                    Label { text: qsTr("Button, RoundButton, ToolButton"); font.bold: true }

                    RowLayout {
                        spacing: 12
                        Button {
                            text: qsTr("Button")
                            onClicked: clickLabel.text = qsTr("Button clicked")
                        }
                        RoundButton {
                            text: "+"
                            onClicked: clickLabel.text = qsTr("RoundButton clicked")
                        }
                        ToolButton {
                            text: qsTr("Tool")
                            onClicked: clickLabel.text = qsTr("ToolButton clicked")
                        }
                    }

                    Label { id: clickLabel; text: qsTr("(click a button)"); color: "#666" }

                    ToolBar {
                        Layout.fillWidth: true
                        Row {
                            anchors.fill: parent
                            spacing: 4
                            ToolButton { text: qsTr("Cut") }
                            ToolButton { text: qsTr("Copy") }
                            ToolButton { text: qsTr("Paste") }
                        }
                    }

                    Label {
                        wrapMode: Text.WordWrap
                        Layout.fillWidth: true
                        text: qsTr("Label is preferred over Text for themed typography.")
                    }
                }
            }
        }

        // --- Tab 1: Input ---
        Page {
            padding: 16
            ScrollView {
                anchors.fill: parent
                ColumnLayout {
                    width: swipeView.width - 32
                    spacing: 12

                    Label { text: qsTr("TextField & TextArea"); font.bold: true }

                    TextField {
                        Layout.fillWidth: true
                        placeholderText: qsTr("Single-line TextField")
                        selectByMouse: true
                    }

                    TextArea {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 120
                        placeholderText: qsTr("Multi-line TextArea")
                        wrapMode: TextArea.Wrap
                    }
                }
            }
        }

        // --- Tab 2: Selection ---
        Page {
            padding: 16
            ScrollView {
                anchors.fill: parent
                ColumnLayout {
                    width: swipeView.width - 32
                    spacing: 14

                    Label { text: qsTr("CheckBox, RadioButton, Switch, ComboBox"); font.bold: true }

                    CheckBox {
                        id: notifyBox
                        text: qsTr("Enable notifications")
                    }

                    ButtonGroup { id: sizeGroup }

                    RowLayout {
                        RadioButton {
                            text: qsTr("Small")
                            checked: true
                            ButtonGroup.group: sizeGroup
                        }
                        RadioButton {
                            text: qsTr("Medium")
                            ButtonGroup.group: sizeGroup
                        }
                        RadioButton {
                            text: qsTr("Large")
                            ButtonGroup.group: sizeGroup
                        }
                    }

                    Switch {
                        text: qsTr("Extra option")
                        checked: notifyBox.checked
                    }

                    ComboBox {
                        Layout.fillWidth: true
                        model: [qsTr("Red"), qsTr("Green"), qsTr("Blue")]
                        currentIndex: 0
                    }
                }
            }
        }

        // --- Tab 3: Progress & ranges ---
        Page {
            padding: 16
            ScrollView {
                anchors.fill: parent
                ColumnLayout {
                    width: swipeView.width - 32
                    spacing: 16

                    Label { text: qsTr("Slider, RangeSlider, Dial, SpinBox, ProgressBar, BusyIndicator"); font.bold: true }

                    Label { text: qsTr("Slider"); font.pixelSize: 12 }
                    Slider {
                        id: slider
                        Layout.fillWidth: true
                        from: 0
                        to: 100
                        value: 40
                    }

                    Label { text: qsTr("RangeSlider"); font.pixelSize: 12 }
                    RangeSlider {
                        Layout.fillWidth: true
                        from: 0
                        to: 100
                        first.value: 20
                        second.value: 80
                    }

                    RowLayout {
                        Label { text: qsTr("Dial:") }
                        Dial {
                            id: dial
                            from: 0
                            to: 10
                            stepSize: 1
                            value: 3
                        }
                        Label { text: qsTr("Value: %1").arg(Math.round(dial.value)) }
                    }

                    RowLayout {
                        Label { text: qsTr("SpinBox:") }
                        SpinBox {
                            id: spin
                            from: 0
                            to: 99
                            value: 7
                            editable: true
                        }
                    }

                    Label { text: qsTr("ProgressBar (follows slider)"); font.pixelSize: 12 }
                    ProgressBar {
                        Layout.fillWidth: true
                        value: slider.value / slider.to
                    }

                    RowLayout {
                        Label { text: qsTr("BusyIndicator:") }
                        BusyIndicator { running: true }
                    }
                }
            }
        }
    }

    footer: TabBar {
        id: tabBar
        onCurrentIndexChanged: swipeView.currentIndex = currentIndex

        TabButton { text: qsTr("Buttons") }
        TabButton { text: qsTr("Input") }
        TabButton { text: qsTr("Selection") }
        TabButton { text: qsTr("Progress") }
    }
}
