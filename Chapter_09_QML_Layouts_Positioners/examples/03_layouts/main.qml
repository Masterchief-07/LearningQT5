import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Layouts 1.15

Window {
    visible: true
    width: 640
    height: 520
    minimumWidth: 400
    minimumHeight: 320
    title: "Chapter 09 — Qt Quick Layouts (resize the window)"

    Rectangle {
        anchors.fill: parent
        color: "#2c3e50"
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 12

        Text {
            Layout.fillWidth: true
            text: "RowLayout / ColumnLayout / GridLayout share extra space. Drag the window edges."
            wrapMode: Text.WordWrap
            color: "#ecf0f1"
            font.pixelSize: 13
        }

        // --- RowLayout: middle region grows ---
        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredHeight: 200
            spacing: 10

            Rectangle {
                Layout.preferredWidth: 100
                Layout.minimumWidth: 72
                Layout.maximumWidth: 140
                Layout.fillHeight: true
                color: "#e74c3c"
                radius: 4
                Text {
                    anchors.centerIn: parent
                    text: "Fixed\nrange"
                    horizontalAlignment: Text.AlignHCenter
                    color: "white"
                    font.pixelSize: 11
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.minimumWidth: 80
                color: "#27ae60"
                radius: 4
                Text {
                    anchors.centerIn: parent
                    text: "Layout.fillWidth: true"
                    color: "white"
                    font.pixelSize: 12
                }
            }

            Rectangle {
                Layout.preferredWidth: 120
                Layout.fillHeight: true
                Layout.fillWidth: false
                color: "#3498db"
                radius: 4
                Text {
                    anchors.centerIn: parent
                    width: parent.width - 8
                    horizontalAlignment: Text.AlignHCenter
                    wrapMode: Text.WordWrap
                    text: "Preferred 120px"
                    color: "white"
                    font.pixelSize: 11
                }
            }
        }

        // --- ColumnLayout: bottom stack with flexible middle ---
        ColumnLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredHeight: 180
            spacing: 8

            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 40
                Layout.maximumHeight: 56
                color: "#9b59b6"
                radius: 4
                Text {
                    anchors.centerIn: parent
                    text: "Top bar (preferredHeight 40)"
                    color: "white"
                    font.pixelSize: 12
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.minimumHeight: 48
                color: "#f39c12"
                radius: 4
                Text {
                    anchors.centerIn: parent
                    text: "Layout.fillHeight: true — grows when window grows"
                    color: "white"
                    font.pixelSize: 12
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 36
                color: "#1abc9c"
                radius: 4
                Text {
                    anchors.centerIn: parent
                    text: "Bottom strip"
                    color: "white"
                    font.pixelSize: 11
                }
            }
        }

        // --- GridLayout: spans and alignment ---
        GridLayout {
            Layout.fillWidth: true
            Layout.preferredHeight: 140
            columns: 3
            rowSpacing: 8
            columnSpacing: 8

            Rectangle {
                Layout.rowSpan: 2
                Layout.fillHeight: true
                Layout.preferredWidth: 90
                Layout.minimumWidth: 64
                color: "#8e44ad"
                radius: 4
                Text {
                    anchors.centerIn: parent
                    width: parent.width - 6
                    horizontalAlignment: Text.AlignHCenter
                    wrapMode: Text.WordWrap
                    text: "rowSpan: 2"
                    color: "white"
                    font.pixelSize: 11
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 50
                color: "#bdc3c7"
                radius: 4
                Text {
                    anchors.centerIn: parent
                    text: "fillWidth"
                    font.pixelSize: 11
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 50
                Layout.minimumWidth: 80
                Layout.alignment: Qt.AlignVCenter | Qt.AlignHCenter
                color: "#7f8c8d"
                radius: 4
                Text {
                    anchors.centerIn: parent
                    text: "Layout.alignment"
                    color: "white"
                    font.pixelSize: 11
                }
            }

            Rectangle {
                Layout.columnSpan: 2
                Layout.fillWidth: true
                Layout.preferredHeight: 44
                color: "#34495e"
                radius: 4
                Text {
                    anchors.centerIn: parent
                    text: "columnSpan: 2 — stretches across two columns"
                    color: "#ecf0f1"
                    font.pixelSize: 11
                }
            }
        }
    }
}
