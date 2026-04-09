import QtQuick 2.15
import QtQuick.Window 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15

Window {
    width: 650
    height: 400
    visible: true
    title: "Dual List Architecture"

    property int selectedIndex: -1

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 15
        spacing: 10

        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 20

            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true

                Label {
                    text: "List 1 (Originals)"
                    font.bold: true
                }

                ListView {
                    id: view1
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    model: manager.originalObjects
                    delegate: objectDelegate
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true

                Label {
                    text: "List 2 (Tracked)"
                    font.bold: true
                }

                ListView {
                    id: view2
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    model: manager.trackedObjects
                    delegate: objectDelegate
                }
            }
        }

        Row {
            spacing: 10
            Button {
                text: "Delete Index"
                enabled:selectedIndex !== -1
                onClicked: manager.deleteFromOriginal(selectedIndex)
            }

            Button {
                text: "add Data"
                enabled: name.text !== ""
                onClicked: manager.addObject(name.text)
            }

            TextField{
                id:name
                placeholderText: "Enter obj name to add"
            }

            Button {
                text: "Print C++ Status"
                onClicked: manager.printStatus()
            }
        }
    }

    Component {
        id: objectDelegate
        Rectangle {
            width: ListView.view.width
            height: 40
            color: (ListView.view === view1 && index === selectedIndex) ? "#a8d5ff" : "#f8f9fa"
            border.color: "#dee2e6"
            radius: 4

            Text {
                anchors.centerIn: parent
                text: modelData ? modelData.objectName : "DELETED"
                color: modelData ? "black" : "red"
            }

            MouseArea {
                anchors.fill: parent
                onClicked: {
                    selectedIndex = index
                }
            }
        }
    }
}