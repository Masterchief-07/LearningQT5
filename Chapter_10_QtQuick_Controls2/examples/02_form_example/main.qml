import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

ApplicationWindow {
    id: root
    visible: true
    width: 420
    height: 640
    title: qsTr("Registration (form validation demo)")

    property string errorText: ""

    function emailLooksValid(s) {
        if (s.length < 5)
            return false
        var at = s.indexOf("@")
        var dot = s.lastIndexOf(".")
        return at > 0 && dot > at + 1 && dot < s.length - 1
    }

    function validateAndSubmit() {
        var errors = []
        if (nameField.text.trim().length === 0)
            errors.push(qsTr("Name is required."))
        if (!emailLooksValid(emailField.text.trim()))
            errors.push(qsTr("Enter a valid email address."))
        if (countryBox.currentIndex < 0)
            errors.push(qsTr("Select a country."))
        if (ageSpin.value < 13 || ageSpin.value > 120)
            errors.push(qsTr("Age must be between 13 and 120."))
        if (!termsCheck.checked)
            errors.push(qsTr("You must accept the terms."))
        if (bioArea.text.trim().length < 10)
            errors.push(qsTr("Bio should be at least 10 characters."))

        if (errors.length > 0) {
            errorText = errors.join("\n")
            return
        }

        errorText = ""
        successDialog.open()
    }

    Dialog {
        id: successDialog
        title: qsTr("Success")
        modal: true
        width: Math.min(360, root.width - 32)
        x: (root.width - width) / 2
        y: (root.height - height) / 2
        standardButtons: Dialog.Ok

        Label {
            width: parent.width
            wrapMode: Text.WordWrap
            text: qsTr("Form is valid — in a real app you would send this data to a server.\n\nName: %1\nEmail: %2\nCountry: %3\nAge: %4\nPlan: %5")
                .arg(nameField.text)
                .arg(emailField.text)
                .arg(countryBox.currentText)
                .arg(ageSpin.value)
                .arg(planGroup.checkedButton ? planGroup.checkedButton.text : "")
        }
    }

    ScrollView {
        anchors.fill: parent
        clip: true

        ColumnLayout {
            width: root.width - 24
            spacing: 12
            anchors.margins: 12

            Label {
                text: qsTr("Create account")
                font.pixelSize: 22
                font.bold: true
                Layout.topMargin: 8
            }

            GroupBox {
                title: qsTr("Profile")
                Layout.fillWidth: true

                GridLayout {
                    anchors.fill: parent
                    columns: 2
                    columnSpacing: 10
                    rowSpacing: 8

                    Label { text: qsTr("Full name *") }
                    TextField {
                        id: nameField
                        Layout.fillWidth: true
                        placeholderText: qsTr("Jane Doe")
                        selectByMouse: true
                    }

                    Label { text: qsTr("Email *") }
                    TextField {
                        id: emailField
                        Layout.fillWidth: true
                        placeholderText: qsTr("you@example.com")
                        inputMethodHints: Qt.ImhEmailCharactersOnly
                    }

                    Label { text: qsTr("Country *") }
                    ComboBox {
                        id: countryBox
                        Layout.fillWidth: true
                        editable: false
                        placeholderText: qsTr("Choose a country…")
                        model: [qsTr("France"), qsTr("Canada"), qsTr("Japan"), qsTr("Other")]
                        currentIndex: -1
                    }

                    Label { text: qsTr("Age *") }
                    SpinBox {
                        id: ageSpin
                        from: 13
                        to: 120
                        value: 21
                        editable: true
                    }
                }
            }

            GroupBox {
                title: qsTr("Plan (exclusive choice)")
                Layout.fillWidth: true

                ButtonGroup { id: planGroup }

                ColumnLayout {
                    anchors.fill: parent
                    spacing: 4
                    RadioButton {
                        text: qsTr("Free")
                        checked: true
                        ButtonGroup.group: planGroup
                    }
                    RadioButton {
                        text: qsTr("Pro")
                        ButtonGroup.group: planGroup
                    }
                    RadioButton {
                        text: qsTr("Team")
                        ButtonGroup.group: planGroup
                    }
                }
            }

            GroupBox {
                title: qsTr("Terms & bio")
                Layout.fillWidth: true

                ColumnLayout {
                    anchors.fill: parent
                    spacing: 10
                    width: parent.width

                    CheckBox {
                        id: termsCheck
                        text: qsTr("I accept the terms and privacy policy *")
                    }

                    Label { text: qsTr("About you *") }
                    TextArea {
                        id: bioArea
                        Layout.fillWidth: true
                        Layout.preferredHeight: 100
                        placeholderText: qsTr("At least 10 characters…")
                        wrapMode: TextArea.Wrap
                    }
                }
            }

            Label {
                id: errorBanner
                visible: errorText.length > 0
                Layout.fillWidth: true
                wrapMode: Text.WordWrap
                color: "#c62828"
                text: errorText
            }

            Button {
                text: qsTr("Submit")
                Layout.fillWidth: true
                highlighted: true
                onClicked: validateAndSubmit()
            }

            Item { Layout.fillHeight: true; Layout.minimumHeight: 24 }
        }
    }
}
