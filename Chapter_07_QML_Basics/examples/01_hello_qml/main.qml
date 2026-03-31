import QtQuick 2.15
import QtQuick.Window 2.15

Window {
    visible: true
    width: 400
    height: 300
    title: "Hello QML"

    Rectangle {
        anchors.centerIn: parent
        width: 200
        height: 100
        color: "#3498db"
        radius: 10

        Text {
            anchors.centerIn: parent
            text: "Hello, QML World!"
            font.pixelSize: 20
            color: "white"
        }
    }
}
