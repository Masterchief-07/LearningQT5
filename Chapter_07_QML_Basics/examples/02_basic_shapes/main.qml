import QtQuick 2.15
import QtQuick.Window 2.15

Window {
    id: win
    visible: true
    width: 480
    height: 560
    title: "Basic Shapes"

    Rectangle {
        anchors.fill: parent
        color: "#ecf0f1"
    }

    Column {
        id: content
        anchors.fill: parent
        anchors.margins: 16
        spacing: 12

        Text {
            width: parent.width
            text: "Rectangles, text, image, and bindings"
            font.pixelSize: 18
            font.bold: true
            color: "#2c3e50"
        }

        // Property binding: bar width tracks parent (content) width
        Rectangle {
            id: bindingBar
            width: parent.width * 0.75
            height: 28
            color: "#3498db"
            radius: 6
            border.width: 2
            border.color: "#2980b9"

            Text {
                anchors.centerIn: parent
                text: "width = parent.width × 0.75 (" + Math.round(bindingBar.width) + " px)"
                font.pixelSize: 11
                color: "white"
            }
        }

        Row {
            spacing: 10
            width: parent.width

            Rectangle {
                width: (parent.width - parent.spacing * 2) / 3
                height: 70
                color: "#e74c3c"
                radius: 0
                border.width: 0
            }

            Rectangle {
                width: (parent.width - parent.spacing * 2) / 3
                height: 70
                color: "#f1c40f"
                radius: 16
                border.width: 3
                border.color: "#d68910"
            }

            Rectangle {
                width: (parent.width - parent.spacing * 2) / 3
                height: 70
                color: "#2ecc71"
                radius: 35
                border.width: 1
                border.color: "#1e8449"
            }
        }

        Text {
            width: parent.width
            text: "Different fonts and colors"
            font.pixelSize: 14
            font.family: "Segoe UI"
            color: "#34495e"
        }

        Row {
            spacing: 16
            width: parent.width

            Text {
                text: "Pixel 22"
                font.pixelSize: 22
                color: "#8e44ad"
            }

            Text {
                text: "Bold label"
                font.pixelSize: 14
                font.bold: true
                font.italic: true
                color: "#c0392b"
            }

            Text {
                width: 140
                text: "This line is elided when too long for the box"
                font.pixelSize: 12
                color: "#16a085"
                elide: Text.ElideRight
            }
        }

        Text {
            width: parent.width
            wrapMode: Text.WordWrap
            text: "Word wrap: resize the window and this paragraph reflows. Width is bound to parent.width."
            font.pixelSize: 12
            color: "#7f8c8d"
        }

        Text {
            width: parent.width
            text: "Image (1×1 PNG via data URL — add qrc:/your.png for real assets)"
            font.pixelSize: 12
            color: "#2c3e50"
        }

        Row {
            spacing: 20
            width: parent.width

            // Tiny valid PNG (red pixel) so Image loads without extra files.
            // For production: add <file>images/logo.png</file> to qml.qrc and set source: "qrc:/images/logo.png"
            Image {
                id: sampleImage
                width: 80
                height: 80
                fillMode: Image.PreserveAspectFit
                source: "data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAYAAAAfFcSJAAAADUlEQVR42mP8z8BQDwAEhQGAhKmMIQAAAABJRU5ErkJggg=="
            }

            Rectangle {
                width: parent.width - sampleImage.width - parent.spacing
                height: sampleImage.height
                color: "#bdc3c7"
                radius: 4

                Text {
                    anchors.centerIn: parent
                    width: parent.width - 8
                    wrapMode: Text.WordWrap
                    horizontalAlignment: Text.AlignHCenter
                    text: "fillMode: PreserveAspectFit — use qrc:/ or file:/// for local images"
                    font.pixelSize: 10
                    color: "#2c3e50"
                }
            }
        }

        Item {
            width: parent.width
            height: 80

            Rectangle {
                anchors.fill: parent
                color: "#dfe6e9"
                radius: 8
                border.width: 1
                border.color: "#b2bec3"
            }

            Text {
                anchors.centerIn: parent
                width: parent.width - 16
                horizontalAlignment: Text.AlignHCenter
                text: "Outer Column width: " + Math.round(content.width) + " px — bindingBar uses it automatically."
                font.pixelSize: 11
                color: "#636e72"
                wrapMode: Text.WordWrap
            }
        }
    }
}
