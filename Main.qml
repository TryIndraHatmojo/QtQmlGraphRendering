import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import GraphRenderer 1.0

ApplicationWindow {
    id: window
    width: 900
    height: 600
    visible: true
    title: qsTr("Graph Node Drawer")

    property string errorMessage: ""
    property var graphNodes: []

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
                    text: "Graph Visualization"
                    font.bold: true
                    font.pixelSize: 16
                    Layout.fillWidth: true
                }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    color: "#fafafa"
                    border.color: "#e0e0e0"
                    border.width: 1
                    radius: 4

                    Item {
                        anchors.fill: parent
                        anchors.margins: 8

                        GraphRenderer {
                            id: graphRenderer
                            anchors.fill: parent
                            nodes: window.graphNodes
                            gridColor: "#f0f0f0"
                            axisColor: "#333333"
                            lineColor: "#2196f3"
                            nodeColor: "#ff5722"
                        }

                        // Tick labels for X axis
                        Repeater {
                            id: xAxisLabels
                            model: graphRenderer.nodes.length > 0 ? 11 : 0
                            
                            Text {
                                property real dataValue: {
                                    if (graphRenderer.nodes.length === 0) return 0
                                    let minX = Math.min(...graphRenderer.nodes.map(n => n.x))
                                    let maxX = Math.max(...graphRenderer.nodes.map(n => n.x))
                                    let range = maxX - minX || 1
                                    return minX + (range * index / 10)
                                }
                                
                                x: {
                                    if (graphRenderer.nodes.length === 0) return 0
                                    let margin = 50
                                    let availableWidth = parent.width - 2 * margin
                                    return margin + (availableWidth * index / 10) - width / 2
                                }
                                
                                y: parent.height - 25
                                
                                text: dataValue.toFixed(1)
                                font.pixelSize: 10
                                color: "#666"
                            }
                        }

                        // Tick labels for Y axis
                        Repeater {
                            id: yAxisLabels
                            model: graphRenderer.nodes.length > 0 ? 9 : 0
                            
                            Text {
                                property real dataValue: {
                                    if (graphRenderer.nodes.length === 0) return 0
                                    let minY = Math.min(...graphRenderer.nodes.map(n => n.y))
                                    let maxY = Math.max(...graphRenderer.nodes.map(n => n.y))
                                    let range = maxY - minY || 1
                                    return minY + (range * (8 - index) / 8)
                                }
                                
                                x: 5
                                
                                y: {
                                    if (graphRenderer.nodes.length === 0) return 0
                                    let margin = 50
                                    let availableHeight = parent.height - 2 * margin
                                    return margin + (availableHeight * index / 8) - height / 2
                                }
                                
                                text: dataValue.toFixed(1)
                                font.pixelSize: 10
                                color: "#666"
                            }
                        }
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
