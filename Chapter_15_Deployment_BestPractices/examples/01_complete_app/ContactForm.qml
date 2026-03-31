import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Popup {
    id: root

    signal accepted(string name, string phone, string email)

    modal: true
    focus: true
    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside

    parent: Overlay.overlay
    anchors.centerIn: parent
    width: Math.min(440, Overlay.overlay.width - 32)
    padding: 20

    onOpened: {
        errorLabel.text = ""
        nameField.text = ""
        phoneField.text = ""
        emailField.text = ""
        nameField.forceActiveFocus()
    }

    function submit() {
        const n = nameField.text.trim()
        if (n.length === 0) {
            errorLabel.text = qsTr("Name is required.")
            nameField.forceActiveFocus()
            return
        }
        errorLabel.text = ""
        root.accepted(n, phoneField.text.trim(), emailField.text.trim())
        root.close()
    }

    background: Rectangle {
        radius: 8
        color: root.palette.base
        border.color: Qt.lighter(root.palette.mid, 1.4)
        border.width: 1
    }

    contentItem: ColumnLayout {
        id: formColumn
        width: root.availableWidth
        spacing: 12

        Label {
            text: qsTr("New contact")
            font.bold: true
            font.pixelSize: 18
            Layout.fillWidth: true
        }

        Label {
            id: errorLabel
            visible: text.length > 0
            text: ""
            color: "#c62828"
            wrapMode: Text.WordWrap
            Layout.fillWidth: true
        }

        Label { text: qsTr("Name *") }
        TextField {
            id: nameField
            Layout.fillWidth: true
            placeholderText: qsTr("Full name")
            selectByMouse: true
            onAccepted: root.submit()
        }

        Label { text: qsTr("Phone") }
        TextField {
            id: phoneField
            Layout.fillWidth: true
            placeholderText: qsTr("+1 …")
            inputMethodHints: Qt.ImhDialableCharactersOnly
            selectByMouse: true
        }

        Label { text: qsTr("Email") }
        TextField {
            id: emailField
            Layout.fillWidth: true
            placeholderText: qsTr("name@example.com")
            inputMethodHints: Qt.ImhEmailCharactersOnly
            selectByMouse: true
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.topMargin: 8
            spacing: 8
            Item { Layout.fillWidth: true }
            Button {
                text: qsTr("Cancel")
                flat: true
                onClicked: root.close()
            }
            Button {
                text: qsTr("Add")
                highlighted: true
                onClicked: root.submit()
            }
        }
    }
}
