import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import CreateGraphQSGGeometryNode

ApplicationWindow {
    id: window
    width: 900
    height: 600
    visible: true
    title: qsTr("Graph Node Drawer - QPainter Implementation")

    property string errorMessage: ""
    property var graphNodes: []
    property real zoomLevel: 1.0

    SplitView {
        anchors.fill: parent
        orientation: Qt.Horizontal

        // Left Column - Input Section
        Rectangle {
            SplitView.preferredWidth: 350
            SplitView.minimumWidth: 250
            color: "#f5f5f5"
            border.color: "#ddd"
            border.width: 1

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 16
                spacing: 12

                // Title
                Label {
                    text: "Node Input"
                    font.bold: true
                    font.pixelSize: 16
                    Layout.fillWidth: true
                }

                // Instructions
                Label {
                    text: "Format: x,y (one pair per line)"
                    font.pixelSize: 12
                    color: "#666"
                    Layout.fillWidth: true
                }

                // Input TextArea
                ScrollView {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    Layout.preferredHeight: 300

                    TextArea {
                        id: inputArea
                        placeholderText: "Example:\n0,0\n10,20\n20,40\n30,60"
                        text: "0,0\n10,20\n20,40\n30,60\n40,80"
                        wrapMode: TextArea.Wrap
                        selectByMouse: true
                        font.family: "Courier New"
                        font.pixelSize: 12

                        background: Rectangle {
                            color: "white"
                            border.color: "#ccc"
                            border.width: 1
                            radius: 4
                        }
                    }
                }

                // Error Message
                Label {
                    id: errorLabel
                    text: window.errorMessage
                    color: "#d32f2f"
                    visible: window.errorMessage !== ""
                    Layout.fillWidth: true
                    wrapMode: Label.WordWrap
                    font.pixelSize: 11
                }

                // Buttons
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 8

                    Button {
                        text: "Clear"
                        Layout.preferredWidth: 80
                        onClicked: {
                            inputArea.text = ""
                            window.errorMessage = ""
                            window.graphNodes = []
                        }

                        background: Rectangle {
                            color: parent.pressed ? "#e0e0e0" : parent.hovered ? "#f0f0f0" : "#ffffff"
                            border.color: "#ccc"
                            border.width: 1
                            radius: 4
                        }
                    }

                    Button {
                        text: "Draw Graph"
                        Layout.fillWidth: true
                        highlighted: true
                        onClicked: parseAndDrawNodes()

                        background: Rectangle {
                            color: parent.pressed ? "#1976d2" : parent.hovered ? "#2196f3" : "#1e88e5"
                            border.color: "#1565c0"
                            border.width: 1
                            radius: 4
                        }

                        contentItem: Text {
                            text: parent.text
                            color: "white"
                            font.bold: true
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
                        }
                    }
                }

                // Node count info
                Label {
                    text: window.graphNodes.length > 0 ? 
                          `Nodes: ${window.graphNodes.length}` : ""
                    font.pixelSize: 11
                    color: "#666"
                    Layout.fillWidth: true
                }
            }
        }

        // Right Column - Graph Display
        Rectangle {
            SplitView.preferredWidth: 550
            SplitView.minimumWidth: 300
            color: "white"
            border.color: "#ddd"
            border.width: 1

            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 16
                spacing: 8

                Label {
                    text: "Graph Visualization - QPainter"
                    font.bold: true
                    font.pixelSize: 16
                    Layout.fillWidth: true
                }

                // Zoom Control Section
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 12

                    Label {
                        text: "Zoom:"
                        font.pixelSize: 12
                        color: "#666"
                    }

                    Slider {
                        id: zoomSlider
                        Layout.fillWidth: true
                        from: 0.1
                        to: 5.0
                        stepSize: 0.1
                        value: window.zoomLevel
                        
                        background: Rectangle {
                            x: zoomSlider.leftPadding
                            y: zoomSlider.topPadding + zoomSlider.availableHeight / 2 - height / 2
                            implicitWidth: 200
                            implicitHeight: 4
                            width: zoomSlider.availableWidth
                            height: implicitHeight
                            radius: 2
                            color: "#e0e0e0"

                            Rectangle {
                                width: zoomSlider.visualPosition * parent.width
                                height: parent.height
                                color: "#2196f3"
                                radius: 2
                            }
                        }

                        handle: Rectangle {
                            x: zoomSlider.leftPadding + zoomSlider.visualPosition * (zoomSlider.availableWidth - width)
                            y: zoomSlider.topPadding + zoomSlider.availableHeight / 2 - height / 2
                            implicitWidth: 20
                            implicitHeight: 20
                            radius: 10
                            color: zoomSlider.pressed ? "#1976d2" : "#2196f3"
                            border.color: "#1565c0"
                            border.width: 1
                        }

                        onValueChanged: {
                            window.zoomLevel = value
                            graphRenderer.zoomLevel = value
                        }
                    }

                    Label {
                        text: (window.zoomLevel * 100).toFixed(0) + "%"
                        font.pixelSize: 12
                        color: "#333"
                        Layout.preferredWidth: 40
                    }

                    Button {
                        text: "Reset"
                        Layout.preferredWidth: 60
                        onClicked: {
                            window.zoomLevel = 1.0
                            zoomSlider.value = 1.0
                        }

                        background: Rectangle {
                            color: parent.pressed ? "#e0e0e0" : parent.hovered ? "#f0f0f0" : "#ffffff"
                            border.color: "#ccc"
                            border.width: 1
                            radius: 4
                        }
                    }
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    color: "#fafafa"
                    border.color: "#e0e0e0"
                    border.width: 1
                    radius: 4

                    GraphRenderer {
                        id: graphRenderer
                        anchors.fill: parent
                        anchors.margins: 8
                        nodes: window.graphNodes
                        zoomLevel: window.zoomLevel
                        
                        gridColor: "#f0f0f0"
                        axisColor: "#333333"
                        lineColor: "#2196f3"
                        nodeColor: "#ff5722"
                        tickLabelColor: "#666666"
                        tickLabelSize: 10
                    }

                    // Placeholder text when no nodes
                    Label {
                        anchors.centerIn: parent
                        text: "Enter node coordinates and click 'Draw Graph'"
                        color: "#999"
                        visible: window.graphNodes.length === 0
                        font.pixelSize: 14
                    }
                }
            }
        }
    }

    // Parse input and create nodes
    function parseAndDrawNodes() {
        window.errorMessage = ""
        let nodes = []
        
        try {
            let lines = inputArea.text.split('\n')
            
            for (let i = 0; i < lines.length; i++) {
                let line = lines[i].trim()
                if (line === "") continue
                
                let parts = line.split(',')
                if (parts.length !== 2) {
                    throw new Error(`Line ${i + 1}: Expected format 'x,y', got '${line}'`)
                }
                
                let x = parseFloat(parts[0].trim())
                let y = parseFloat(parts[1].trim())
                
                if (isNaN(x) || isNaN(y)) {
                    throw new Error(`Line ${i + 1}: Invalid numbers in '${line}'`)
                }
                
                nodes.push({ x: x, y: y })
            }
            
            if (nodes.length === 0) {
                throw new Error("No valid nodes found")
            }
            
            window.graphNodes = nodes
            
        } catch (error) {
            window.errorMessage = error.message
            console.log("Parse error:", error.message)
        }
    }
}
