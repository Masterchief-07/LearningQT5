import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Layouts 1.15

Window {
    id: window
    visible: true
    width: 400
    height: 420
    title: "Components & Properties"

    component StatusBadge: Rectangle {
        id: badgeRoot
        property string badgeText: "Live"
        implicitWidth: badgeLabel.implicitWidth + 16
        implicitHeight: badgeLabel.implicitHeight + 8
        radius: implicitHeight / 2
        color: "#e74c3c"

        Text {
            id: badgeLabel
            anchors.centerIn: parent
            text: badgeRoot.badgeText
            color: "white"
            font.pixelSize: 11
            font.bold: true
        }
    }

    ColumnLayout {
        anchors.centerIn: parent
        width: parent.width - 40
        spacing: 20

        RowLayout {
            Layout.fillWidth: true
            spacing: 10

            Text {
                text: "Dashboard"
                font.pixelSize: 22
                font.bold: true
                color: "#2c3e50"
            }

            StatusBadge {
                badgeText: "Qt 5.15"
                Layout.alignment: Qt.AlignVCenter
            }
        }

        StatusCard {
            id: card
            Layout.fillWidth: true
            title: "Cloud sync"
            description: "Files are synchronized when this feature is enabled."
            statusColor: "#3498db"
            active: featureSwitch.checked
            onCardClicked: {
                window.title = "Card clicked: " + card.title
                console.log("StatusCard clicked")
            }
        }

        ToggleSwitch {
            id: featureSwitch
            Layout.fillWidth: true
            label: "Enable cloud sync"
            checked: true
            onToggled: console.log("Switch toggled:", checked)
        }

        StatusCard {
            Layout.fillWidth: true
            title: "Local only"
            description: "No network access; data stays on this device."
            statusColor: "#95a5a6"
            active: !featureSwitch.checked
        }
    }
}
