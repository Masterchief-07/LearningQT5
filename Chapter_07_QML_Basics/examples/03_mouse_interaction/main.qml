import QtQuick 2.15
import QtQuick.Window 2.15

Window {
    id: win
    visible: true
    width: 440
    height: 480
    title: "Mouse Interaction"

    Rectangle {
        anchors.fill: parent
        color: "#ecf0f1"
    }

    Column {
        id: rootColumn
        anchors.fill: parent
        anchors.margins: 16
        spacing: 14

        property int globalClicks: 0

        Text {
            width: parent.width
            text: "MouseArea: click, hover, and position"
            font.pixelSize: 17
            font.bold: true
            color: "#2c3e50"
        }

        // Click toggles color (simple state via property + binding)
        Rectangle {
            id: clickTarget
            width: parent.width
            height: 72
            radius: 8
            color: clickedOnce ? "#27ae60" : "#3498db"
            border.width: hoverArea.containsMouse ? 3 : 1
            border.color: hoverArea.containsMouse ? "#f39c12" : "#2980b9"

            property bool clickedOnce: false

            MouseArea {
                id: hoverArea
                anchors.fill: parent
                hoverEnabled: true
                onClicked: clickTarget.clickedOnce = !clickTarget.clickedOnce
            }

            Text {
                anchors.centerIn: parent
                text: hoverArea.containsMouse
                      ? "Hovering — click to toggle color"
                      : "Click rectangle to toggle green / blue"
                font.pixelSize: 13
                color: "white"
            }
        }

        Text {
            id: clickLabel
            width: parent.width
            text: "Global click count: " + rootColumn.globalClicks
            font.pixelSize: 14
            color: "#34495e"
        }

        Rectangle {
            id: countPad
            width: parent.width
            height: 56
            color: "#dfe6e9"
            radius: 6

            MouseArea {
                anchors.fill: parent
                onClicked: rootColumn.globalClicks += 1
            }

            Text {
                anchors.centerIn: parent
                text: "Click here to increment count"
                font.pixelSize: 12
                color: "#636e72"
            }
        }

        Text {
            width: parent.width
            text: "Move the mouse in the pad below — orange square follows (onPositionChanged)."
            font.pixelSize: 12
            color: "#7f8c8d"
            wrapMode: Text.WordWrap
        }

        Item {
            id: trackPad
            width: parent.width
            height: 180
            clip: true

            Rectangle {
                anchors.fill: parent
                color: "#ffffff"
                border.width: 1
                border.color: "#bdc3c7"
                radius: 6
            }

            MouseArea {
                anchors.fill: parent
                hoverEnabled: true
                onPositionChanged: {
                    follower.x = mouseX - follower.width / 2
                    follower.y = mouseY - follower.height / 2
                }
                onPressed: follower.color = "#e67e22"
                onReleased: follower.color = "#d35400"
            }

            Rectangle {
                id: follower
                width: 36
                height: 36
                radius: 6
                color: "#d35400"
                x: trackPad.width / 2 - width / 2
                y: trackPad.height / 2 - height / 2
            }
        }
    }
}
