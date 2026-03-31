import QtQuick 2.15
import QtQuick.Layouts 1.15

Rectangle {
    id: root

    property string title: ""
    property string description: ""
    property color statusColor: "#3498db"
    property bool active: true

    signal cardClicked()

    implicitWidth: 280
    implicitHeight: layout.implicitHeight + 24
    radius: 10
    color: "#fafafa"
    border.color: active ? Qt.lighter(statusColor, 1.4) : "#dcdde1"
    border.width: 2

    ColumnLayout {
        id: layout
        anchors.fill: parent
        anchors.margins: 14
        spacing: 10

        RowLayout {
            Layout.fillWidth: true
            spacing: 10

            Rectangle {
                width: 12
                height: 12
                radius: 6
                color: active ? statusColor : "#95a5a6"
                Layout.alignment: Qt.AlignVCenter
            }

            Text {
                text: title
                font.pixelSize: 17
                font.bold: true
                color: "#2c3e50"
                Layout.fillWidth: true
            }
        }

        Text {
            text: description
            wrapMode: Text.WordWrap
            Layout.fillWidth: true
            font.pixelSize: 13
            color: "#7f8c8d"
        }
    }

    MouseArea {
        anchors.fill: parent
        hoverEnabled: true
        cursorShape: Qt.PointingHandCursor
        onClicked: root.cardClicked()
    }
}
