import QtQuick 2.15
import QtQuick.Window 2.15

Window {
    visible: true
    width: 520
    height: 640
    title: "Chapter 09 — Positioners (Row, Column, Grid, Flow, Repeater)"

    Rectangle {
        anchors.fill: parent
        color: "#2c3e50"
    }

    Flickable {
        id: flick
        anchors.fill: parent
        contentWidth: width
        contentHeight: contentColumn.implicitHeight + 32
        clip: true

        Column {
            id: contentColumn
            width: flick.width
            spacing: 20
            topPadding: 16
            bottomPadding: 24
            leftPadding: 16
            rightPadding: 16

            Text {
                width: parent.width
                text: "Positioners place children automatically. Each section uses spacing and padding."
                wrapMode: Text.WordWrap
                color: "#ecf0f1"
                font.pixelSize: 14
            }

            // --- Row ---
            Column {
                width: parent.width
                spacing: 8
                Text {
                    text: "Row (horizontal, spacing: 10, padding: 8)"
                    font.pixelSize: 12
                    font.bold: true
                    color: "#bdc3c7"
                }
                Rectangle {
                    width: parent.width
                    height: rowDemo.height + 16
                    color: "#34495e"
                    radius: 6
                    Row {
                        id: rowDemo
                        anchors.centerIn: parent
                        spacing: 10
                        padding: 8
                        Rectangle { width: 44; height: 44; color: "#e74c3c"; radius: 4 }
                        Rectangle { width: 44; height: 44; color: "#2ecc71"; radius: 4 }
                        Rectangle { width: 44; height: 44; color: "#3498db"; radius: 4 }
                        Rectangle { width: 44; height: 44; color: "#f1c40f"; radius: 4 }
                    }
                }
            }

            // --- Column ---
            Column {
                width: parent.width
                spacing: 8
                Text {
                    text: "Column (vertical, spacing: 6, padding: 10)"
                    font.pixelSize: 12
                    font.bold: true
                    color: "#bdc3c7"
                }
                Rectangle {
                    width: parent.width
                    height: colDemo.height + 16
                    color: "#34495e"
                    radius: 6
                    Column {
                        id: colDemo
                        anchors.centerIn: parent
                        spacing: 6
                        padding: 10
                        Rectangle { width: 120; height: 32; color: "#9b59b6"; radius: 4 }
                        Rectangle { width: 120; height: 32; color: "#e67e22"; radius: 4 }
                        Rectangle { width: 120; height: 32; color: "#1abc9c"; radius: 4 }
                    }
                }
            }

            // --- Grid ---
            Column {
                width: parent.width
                spacing: 8
                Text {
                    text: "Grid (3 columns, spacing: 8, flow: LeftToRight)"
                    font.pixelSize: 12
                    font.bold: true
                    color: "#bdc3c7"
                }
                Rectangle {
                    width: parent.width
                    height: gridDemo.height + 16
                    color: "#34495e"
                    radius: 6
                    Grid {
                        id: gridDemo
                        anchors.centerIn: parent
                        columns: 3
                        spacing: 8
                        flow: Grid.LeftToRight

                        Repeater {
                            model: 9
                            Rectangle {
                                width: 56
                                height: 56
                                radius: 4
                                color: Qt.lighter(
                                    ["#c0392b", "#2980b9", "#16a085", "#8e44ad"][index % 4], 1.1)
                            }
                        }
                    }
                }
            }

            // --- Flow ---
            Column {
                width: parent.width
                spacing: 8
                Text {
                    text: "Flow (wraps to next line; width follows parent)"
                    font.pixelSize: 12
                    font.bold: true
                    color: "#bdc3c7"
                }
                Rectangle {
                    width: parent.width
                    height: flowDemo.implicitHeight + 16
                    color: "#34495e"
                    radius: 6
                    Flow {
                        id: flowDemo
                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.top: parent.top
                        anchors.margins: 8
                        spacing: 6

                        Repeater {
                            model: ["Alpha", "Beta", "Gamma", "Delta", "Epsilon", "Zeta"]
                            Rectangle {
                                width: tagText.width + 20
                                height: 32
                                color: "#1a252f"
                                radius: 6
                                Text {
                                    id: tagText
                                    anchors.centerIn: parent
                                    text: modelData
                                    color: "#ecf0f1"
                                    font.pixelSize: 13
                                }
                            }
                        }
                    }
                }
            }

            // --- Repeater inside Column ---
            Column {
                width: parent.width
                spacing: 8
                Text {
                    text: "Repeater + Column (model: 5 items)"
                    font.pixelSize: 12
                    font.bold: true
                    color: "#bdc3c7"
                }
                Rectangle {
                    width: parent.width
                    height: repeaterCol.implicitHeight + 16
                    color: "#34495e"
                    radius: 6
                    Column {
                        id: repeaterCol
                        anchors.left: parent.left
                        anchors.right: parent.right
                        anchors.top: parent.top
                        anchors.margins: 8
                        spacing: 4

                        Repeater {
                            model: 5
                            Rectangle {
                                width: repeaterCol.width
                                height: 36
                                color: index % 2 ? "#7f8c8d" : "#95a5a6"
                                radius: 3
                                Text {
                                    anchors.left: parent.left
                                    anchors.leftMargin: 12
                                    anchors.verticalCenter: parent.verticalCenter
                                    text: "Item " + (index + 1)
                                    color: "white"
                                    font.pixelSize: 14
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
