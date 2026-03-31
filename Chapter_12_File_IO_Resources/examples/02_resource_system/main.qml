import QtQuick 2.15
import QtQuick.Window 2.15

Window {
    id: root
    visible: true
    width: 520
    height: 360
    title: qsTr("Chapter 12 — Resource system (qrc)")

    // Same QML file was loaded with engine.load("qrc:/main.qml") — it lives inside the binary.

    Column {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        Text {
            width: parent.width
            wrapMode: Text.Wrap
            font.pixelSize: 14
            font.bold: true
            text: qsTr("1) Text from C++ (QFile on :/data/message.txt), exposed as context property:")
        }

        Rectangle {
            width: parent.width
            height: cppMessage.height + 16
            color: "#ecf0f1"
            radius: 4
            Text {
                id: cppMessage
                anchors.margins: 8
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.verticalCenter: parent.verticalCenter
                wrapMode: Text.Wrap
                font.pixelSize: 12
                text: typeof embeddedMessageCpp !== "undefined"
                      ? embeddedMessageCpp
                      : qsTr("(context property missing)")
            }
        }

        Text {
            width: parent.width
            wrapMode: Text.Wrap
            font.pixelSize: 14
            font.bold: true
            text: qsTr("2) Same resource read from QML via XMLHttpRequest (qrc:/data/message.txt):")
        }

        Rectangle {
            width: parent.width
            height: Math.max(120, xhrMessage.height + 16)
            color: "#e8f4fc"
            radius: 4
            Text {
                id: xhrMessage
                anchors.margins: 8
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.top: parent.top
                wrapMode: Text.Wrap
                font.pixelSize: 12
                text: qsTr("Loading…")
            }
        }
    }

    Component.onCompleted: {
        var xhr = new XMLHttpRequest()
        xhr.onreadystatechange = function () {
            if (xhr.readyState === XMLHttpRequest.DONE) {
                if (xhr.status === 200 || xhr.status === 0)
                    xhrMessage.text = xhr.responseText
                else
                    xhrMessage.text = qsTr("XHR failed: status ") + xhr.status
            }
        }
        xhr.open("GET", Qt.resolvedUrl("qrc:/data/message.txt"))
        xhr.send()
    }
}
