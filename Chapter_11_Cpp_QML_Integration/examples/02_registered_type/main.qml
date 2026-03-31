import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import com.example 1.0

ApplicationWindow {
    id: window
    visible: true
    width: 440
    height: 400
    title: qsTr("Registered type — ColorMaker")

    ColorMaker {
        id: maker
        algorithm: ColorMaker.Random
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        Label {
            text: qsTr("Color updates from C++ QTimer; pick algorithm (Q_ENUM):")
            wrapMode: Text.WordWrap
            Layout.fillWidth: true
        }

        ComboBox {
            id: algoBox
            Layout.fillWidth: true
            model: [
                qsTr("Random"),
                qsTr("Linear (HSV sweep)"),
                qsTr("Gradient blend")
            ]
            currentIndex: {
                switch (maker.algorithm) {
                case ColorMaker.Random: return 0
                case ColorMaker.Linear: return 1
                case ColorMaker.Gradient: return 2
                default: return 0
                }
            }
            onActivated: {
                if (index === 0)
                    maker.algorithm = ColorMaker.Random
                else if (index === 1)
                    maker.algorithm = ColorMaker.Linear
                else
                    maker.algorithm = ColorMaker.Gradient
            }
        }

        Rectangle {
            Layout.fillWidth: true
            Layout.preferredHeight: 120
            radius: 8
            color: maker.currentColor
            border.color: "#333"
            border.width: 1
        }

        Button {
            text: qsTr("Generate now (generateColor)")
            onClicked: maker.generateColor()
        }

        Label {
            text: qsTr("currentColor bound from Q_PROPERTY")
            font.pointSize: 9
            opacity: 0.7
        }

        Item { Layout.fillHeight: true }
    }
}
