import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import com.example.contacts 1.0

ApplicationWindow {
    id: window
    visible: true
    width: 520
    height: 560
    title: qsTr("C++ model in QML — ContactModel")

    ContactModel {
        id: contactModel
        Component.onCompleted: {
            addContact(qsTr("Ada Lovelace"), "+1 555 0100", "ada@example.com")
            addContact(qsTr("Alan Turing"), "+1 555 0101", "alan@example.com")
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 10

        Label {
            text: qsTr("Add contact (calls Q_INVOKABLE addContact)")
            font.bold: true
        }

        GridLayout {
            columns: 2
            columnSpacing: 8
            rowSpacing: 6
            Layout.fillWidth: true

            Label { text: qsTr("Name") }
            TextField { id: nameField; Layout.fillWidth: true }

            Label { text: qsTr("Phone") }
            TextField { id: phoneField; Layout.fillWidth: true }

            Label { text: qsTr("Email") }
            TextField { id: emailField; Layout.fillWidth: true }
        }

        Button {
            text: qsTr("Add to list")
            onClicked: {
                contactModel.addContact(nameField.text, phoneField.text, emailField.text)
                nameField.clear()
                phoneField.clear()
                emailField.clear()
            }
        }

        Label {
            text: qsTr("Contacts (roles: name, phone, email) — swipe left or tap Remove")
            font.bold: true
        }

        ListView {
            id: listView
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            model: contactModel
            spacing: 4

            delegate: SwipeDelegate {
                id: contactDelegate
                width: listView.width
                height: contentItem.implicitHeight + 20

                contentItem: ColumnLayout {
                    width: contactDelegate.width - 16
                    spacing: 2

                    Label {
                        text: model.name
                        font.bold: true
                        Layout.fillWidth: true
                    }
                    Label {
                        text: model.phone
                        Layout.fillWidth: true
                    }
                    Label {
                        text: model.email
                        Layout.fillWidth: true
                        wrapMode: Text.WordWrap
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        Item { Layout.fillWidth: true }
                        ToolButton {
                            text: qsTr("Remove")
                            onClicked: {
                                contactModel.removeContact(index)
                                contactDelegate.swipe.close()
                            }
                        }
                    }
                }

                swipe.left: Rectangle {
                    color: "#c62828"
                    width: parent.width
                    height: parent.height
                    clip: true

                    Label {
                        anchors.centerIn: parent
                        text: qsTr("Remove")
                        color: "white"
                        font.bold: true
                    }

                    MouseArea {
                        anchors.fill: parent
                        onClicked: {
                            contactModel.removeContact(index)
                            contactDelegate.swipe.close()
                        }
                    }
                }
            }

            ScrollIndicator.vertical: ScrollIndicator { }
        }
    }
}
