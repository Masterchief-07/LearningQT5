import QtQuick 2.15
import QtQuick.Layouts 1.15

RowLayout {
    id: root

    property bool checked: false
    property string label: ""

    signal toggled(bool checked)

    spacing: 12

    Text {
        text: root.label
        font.pixelSize: 14
        color: "#2c3e50"
        Layout.alignment: Qt.AlignVCenter
    }

    Item {
        id: trackHost
        width: 52
        height: 28
        Layout.alignment: Qt.AlignVCenter

        Rectangle {
            id: track
            anchors.fill: parent
            radius: height / 2
            color: root.checked ? "#27ae60" : "#bdc3c7"

            Behavior on color {
                ColorAnimation { duration: 160 }
            }

            Rectangle {
                id: knob
                width: 22
                height: 22
                radius: 11
                color: "white"
                anchors.verticalCenter: parent.verticalCenter
                x: root.checked ? parent.width - width - 3 : 3

                Behavior on x {
                    NumberAnimation { duration: 160; easing.type: Easing.InOutQuad }
                }
            }

            MouseArea {
                anchors.fill: parent
                onClicked: {
                    root.checked = !root.checked
                    root.toggled(root.checked)
                }
            }
        }
    }
}
