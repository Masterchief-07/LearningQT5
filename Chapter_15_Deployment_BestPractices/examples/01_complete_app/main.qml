import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import com.example.contacts 1.0

ApplicationWindow {
    id: window
    visible: true
    width: 480
    height: 640
    minimumWidth: 360
    minimumHeight: 480
    title: qsTr("Contact Manager")

    ContactModel {
        id: contactModel
    }

    header: ToolBar {
        id: toolBar
        height: 48
        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 12
            anchors.rightMargin: 12
            spacing: 8

            Label {
                text: window.title
                font.bold: true
                font.pixelSize: 16
                Layout.fillWidth: true
                elide: Text.ElideRight
            }

            ToolButton {
                text: qsTr("Add")
                font.bold: true
                onClicked: addPopup.open()
                ToolTip.visible: hovered
                ToolTip.text: qsTr("Add a new contact")
            }
        }
    }

    Item {
        anchors.fill: parent

        ListView {
            id: listView
            anchors.fill: parent
            anchors.margins: 8
            clip: true
            spacing: 6
            model: contactModel
            delegate: ContactDelegate { }

            ScrollIndicator.vertical: ScrollIndicator { }

            add: Transition {
                NumberAnimation { property: "opacity"; from: 0; to: 1; duration: 200 }
                NumberAnimation { property: "scale"; from: 0.95; to: 1; duration: 200; easing.type: Easing.OutCubic }
            }
            displaced: Transition {
                NumberAnimation { properties: "x,y"; duration: 180; easing.type: Easing.OutCubic }
            }
        }

        ColumnLayout {
            anchors.centerIn: parent
            width: Math.min(parent.width - 48, 320)
            visible: listView.count === 0
            spacing: 12

            Label {
                text: "\u263A"
                font.pixelSize: 56
                horizontalAlignment: Text.AlignHCenter
                Layout.alignment: Qt.AlignHCenter
                opacity: 0.35
            }
            Label {
                text: qsTr("No contacts yet")
                font.pixelSize: 20
                font.bold: true
                horizontalAlignment: Text.AlignHCenter
                Layout.fillWidth: true
            }
            Label {
                text: qsTr("Tap Add in the toolbar to create your first contact.")
                wrapMode: Text.WordWrap
                horizontalAlignment: Text.AlignHCenter
                Layout.fillWidth: true
                opacity: 0.75
            }
            Button {
                text: qsTr("Add contact")
                highlighted: true
                Layout.alignment: Qt.AlignHCenter
                Layout.topMargin: 8
                onClicked: addPopup.open()
            }
        }
    }

    ContactForm {
        id: addPopup
        onAccepted: function (name, phone, email) {
            contactModel.addContact(name, phone, email)
        }
    }
}
