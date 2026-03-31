import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Layouts 1.15

Window {
    id: window
    visible: true
    width: 420
    height: 320
    title: "Custom Button Component"

    ColumnLayout {
        anchors.centerIn: parent
        spacing: 16

        MyButton {
            text: "Primary"
            buttonColor: "#3498db"
            textColor: "white"
            onClicked: console.log("Primary clicked")
            Layout.alignment: Qt.AlignHCenter
        }

        MyButton {
            text: "Success"
            buttonColor: "#27ae60"
            textColor: "white"
            onClicked: console.log("Success clicked")
            Layout.alignment: Qt.AlignHCenter
        }

        MyButton {
            text: "Warning"
            buttonColor: "#f39c12"
            textColor: "#2c3e50"
            onClicked: console.log("Warning clicked")
            Layout.alignment: Qt.AlignHCenter
        }

        MyButton {
            text: "Danger"
            buttonColor: "#e74c3c"
            textColor: "white"
            onClicked: {
                window.title = "Danger button pressed!"
                console.log("Danger clicked")
            }
            Layout.alignment: Qt.AlignHCenter
        }

        MyButton {
            id: styledBtn
            text: "Tiny label"
            buttonColor: "#9b59b6"
            textColor: "white"
            onClicked: console.log("Styled:", styledBtn.label.text)

            Component.onCompleted: styledBtn.label.font.pixelSize = 12
        }
    }
}
