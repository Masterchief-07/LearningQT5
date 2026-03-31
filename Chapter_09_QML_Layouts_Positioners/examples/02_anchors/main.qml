import QtQuick 2.15
import QtQuick.Window 2.15

Window {
    visible: true
    width: 720
    height: 480
    minimumWidth: 480
    minimumHeight: 360
    title: "Chapter 09 — Anchors (header, footer, sidebar, content, margins)"

    Rectangle {
        anchors.fill: parent
        color: "#ecf0f1"
    }

    // Header — top of window, full width, fixed height
    Rectangle {
        id: header
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.top: parent.top
        height: 52
        color: "#2c3e50"

        Text {
            anchors.left: parent.left
            anchors.leftMargin: 16
            anchors.verticalCenter: parent.verticalCenter
            text: "Header (anchors.top, left, right)"
            color: "white"
            font.pixelSize: 16
        }
    }

    // Footer — bottom of window
    Rectangle {
        id: footer
        anchors.left: parent.left
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        height: 44
        color: "#34495e"

        Text {
            anchors.centerIn: parent
            text: "Footer (anchors.bottom, left, right)"
            color: "#bdc3c7"
            font.pixelSize: 13
        }
    }

    // Sidebar — left strip between header and footer
    Rectangle {
        id: sidebar
        anchors.left: parent.left
        anchors.top: header.bottom
        anchors.bottom: footer.top
        width: 160
        color: "#95a5a6"

        Text {
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.top: parent.top
            anchors.topMargin: 16
            width: parent.width - 16
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
            text: "Sidebar\n(anchors.left, top, bottom)"
            color: "white"
            font.pixelSize: 12
        }
    }

    // Content — fills remaining space with margins inside
    Rectangle {
        id: content
        anchors.left: sidebar.right
        anchors.right: parent.right
        anchors.top: header.bottom
        anchors.bottom: footer.top
        anchors.margins: 0
        color: "#dfe6e9"

        Rectangle {
            anchors.fill: parent
            anchors.margins: 12
            color: "white"
            border.color: "#bdc3c7"
            border.width: 1
            radius: 4

            Text {
                anchors.left: parent.left
                anchors.top: parent.top
                anchors.margins: 12
                text: "Content area (fill between header, footer, sidebar) with 12px margins."
                font.pixelSize: 13
                color: "#2c3e50"
            }

            // Centered badge
            Rectangle {
                anchors.centerIn: parent
                width: 200
                height: 80
                radius: 8
                color: "#3498db"

                Text {
                    anchors.centerIn: parent
                    text: "Centered\n(anchors.centerIn)"
                    horizontalAlignment: Text.AlignHCenter
                    color: "white"
                    font.pixelSize: 14
                }
            }

            // Corner note with individual margins
            Rectangle {
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                anchors.rightMargin: 16
                anchors.bottomMargin: 16
                width: 180
                height: 48
                color: "#e8f4fc"
                border.color: "#3498db"
                border.width: 1
                radius: 4

                Text {
                    anchors.fill: parent
                    anchors.margins: 8
                    text: "Margins: right 16, bottom 16"
                    font.pixelSize: 11
                    color: "#2c3e50"
                    wrapMode: Text.WordWrap
                }
            }
        }
    }
}
