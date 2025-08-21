import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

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

                    Canvas {
                        id: graphCanvas
                        anchors.fill: parent
                        anchors.margins: 8
                        property var nodes: window.graphNodes
                        
                        onNodesChanged: requestPaint()
                        onWidthChanged: requestPaint()
                        onHeightChanged: requestPaint()
                        
                        onPaint: {
                            let ctx = getContext("2d")
                            ctx.clearRect(0, 0, width, height)
                            
                            if (!nodes || nodes.length === 0) return
                            
                            // Calculate bounds for auto-scaling
                            let minX = Math.min(...nodes.map(n => n.x))
                            let maxX = Math.max(...nodes.map(n => n.x))
                            let minY = Math.min(...nodes.map(n => n.y))
                            let maxY = Math.max(...nodes.map(n => n.y))
                            
                            // Add padding and handle single point case
                            let padding = 40
                            let rangeX = maxX - minX || 100
                            let rangeY = maxY - minY || 100
                            
                            let scaleX = (width - padding * 2) / rangeX
                            let scaleY = (height - padding * 2) / rangeY
                            
                            // Use same scale for both axes to maintain aspect ratio
                            let scale = Math.min(scaleX, scaleY)
                            
                            // Center the graph
                            let offsetX = (width - rangeX * scale) / 2
                            let offsetY = (height - rangeY * scale) / 2
                            
                            // Transform coordinates
                            function transformX(x) {
                                return offsetX + (x - minX) * scale
                            }
                            
                            function transformY(y) {
                                return height - (offsetY + (y - minY) * scale)
                            }
                            
                            // Draw grid lines
                            ctx.strokeStyle = "#f0f0f0"
                            ctx.lineWidth = 1
                            for (let i = 0; i <= 10; i++) {
                                let x = (width / 10) * i
                                let y = (height / 10) * i
                                
                                ctx.beginPath()
                                ctx.moveTo(x, 0)
                                ctx.lineTo(x, height)
                                ctx.stroke()
                                
                                ctx.beginPath()
                                ctx.moveTo(0, y)
                                ctx.lineTo(width, y)
                                ctx.stroke()
                            }
                            
                            // Draw connecting lines
                            if (nodes.length > 1) {
                                ctx.strokeStyle = "#2196f3"
                                ctx.lineWidth = 2
                                ctx.beginPath()
                                
                                let firstPoint = true
                                for (let node of nodes) {
                                    let x = transformX(node.x)
                                    let y = transformY(node.y)
                                    
                                    if (firstPoint) {
                                        ctx.moveTo(x, y)
                                        firstPoint = false
                                    } else {
                                        ctx.lineTo(x, y)
                                    }
                                }
                                ctx.stroke()
                            }
                            
                            // Draw nodes
                            for (let i = 0; i < nodes.length; i++) {
                                let node = nodes[i]
                                let x = transformX(node.x)
                                let y = transformY(node.y)
                                
                                // Node circle
                                ctx.beginPath()
                                ctx.arc(x, y, 6, 0, 2 * Math.PI)
                                ctx.fillStyle = "#ff5722"
                                ctx.fill()
                                ctx.strokeStyle = "#d84315"
                                ctx.lineWidth = 2
                                ctx.stroke()
                                
                                // Node label
                                ctx.fillStyle = "#333"
                                ctx.font = "bold 11px Arial"
                                ctx.textAlign = "center"
                                ctx.fillText(`(${node.x}, ${node.y})`, x, y - 12)
                                
                                // Node index
                                ctx.fillStyle = "white"
                                ctx.font = "bold 10px Arial"
                                ctx.fillText(i.toString(), x, y + 3)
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
