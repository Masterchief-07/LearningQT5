import QtQuick 2.15

Rectangle {
    id: root

    implicitWidth: Math.max(100, label.implicitWidth + 32)
    implicitHeight: 44
    radius: 10

    property string text: "Button"
    property color buttonColor: "#3498db"
    property color textColor: "white"

    property alias label: buttonLabel

    signal clicked()

    color: mouse.pressed ? Qt.darker(buttonColor, 1.15) : buttonColor
    scale: mouse.pressed ? 0.97 : 1.0

    Behavior on scale {
        NumberAnimation { duration: 80; easing.type: Easing.OutQuad }
    }

    Text {
        id: buttonLabel
        anchors.centerIn: parent
        text: root.text
        color: root.textColor
        font.pixelSize: 16
    }

    MouseArea {
        id: mouse
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onClicked: root.clicked()
    }
}
