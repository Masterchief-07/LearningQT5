import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

ApplicationWindow {
    id: window
    visible: true
    width: 420
    height: 360
    title: qsTr("Context property — Backend")

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        Label {
            text: qsTr("User name (bound to backend.userName)")
            font.bold: true
        }

        TextField {
            id: nameField
            Layout.fillWidth: true
            placeholderText: qsTr("Edit name, press Enter")
            Component.onCompleted: text = backend.userName
            Connections {
                target: backend
                function onUserNameChanged() {
                    nameField.text = backend.userName
                }
            }
            onEditingFinished: backend.userName = text
        }

        Label {
            text: qsTr("Counter: %1").arg(backend.counter)
            font.pixelSize: 18
        }

        Button {
            text: qsTr("Increment (backend.incrementCounter)")
            onClicked: backend.incrementCounter()
        }

        Button {
            text: qsTr("Show greeting (backend.getGreeting)")
            onClicked: greetingLabel.text = backend.getGreeting()
        }

        Label {
            id: greetingLabel
            Layout.fillWidth: true
            wrapMode: Text.WordWrap
            text: backend.getGreeting()
        }

        Item { Layout.fillHeight: true }
    }
}
