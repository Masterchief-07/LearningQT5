import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

SwipeDelegate {
    id: root
    width: ListView.view ? ListView.view.width : implicitWidth
    height: contentItem.implicitHeight + 24
    clip: true

    swipe.enabled: true
    swipe.transition: Transition { SmoothedAnimation { duration: 200; velocity: 400 } }

    contentItem: RowLayout {
        id: row
        spacing: 8
        width: root.width - root.leftPadding - root.rightPadding

        ToolButton {
            id: favoriteBtn
            text: model.favorite ? "\u2605" : "\u2606"
            font.pixelSize: 22
            Layout.alignment: Qt.AlignTop
            hoverEnabled: true
            ToolTip.visible: hovered
            ToolTip.text: model.favorite ? qsTr("Remove favorite") : qsTr("Mark as favorite")
            onClicked: {
                const lv = ListView.view
                if (lv && lv.model)
                    lv.model.toggleFavorite(model.index)
            }
            background: Rectangle {
                implicitWidth: 40
                implicitHeight: 40
                radius: 20
                color: favoriteBtn.down ? Qt.darker(favoriteBtn.palette.button, 1.15) : "transparent"
            }
        }

        ColumnLayout {
            spacing: 2
            Layout.fillWidth: true

            Label {
                text: model.name
                font.bold: true
                font.pixelSize: 16
                elide: Text.ElideRight
                Layout.fillWidth: true
            }
            Label {
                text: model.phone.length > 0 ? model.phone : qsTr("— no phone —")
                opacity: model.phone.length > 0 ? 1 : 0.45
                font.pixelSize: 13
                Layout.fillWidth: true
            }
            Label {
                text: model.email.length > 0 ? model.email : qsTr("— no email —")
                opacity: model.email.length > 0 ? 1 : 0.45
                font.pixelSize: 12
                color: root.palette.text
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
            }
        }
    }

    swipe.left: Rectangle {
        color: "#c62828"
        width: root.width
        height: root.height
        clip: true

        Label {
            anchors.centerIn: parent
            text: qsTr("Delete")
            color: "white"
            font.bold: true
            font.pixelSize: 14
        }

        MouseArea {
            anchors.fill: parent
            onClicked: {
                const lv = ListView.view
                if (lv && lv.model) {
                    lv.model.removeContact(model.index)
                    root.swipe.close()
                }
            }
        }
    }
}
