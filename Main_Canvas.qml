import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

ApplicationWindow {
    id: window
    width: 900
    height: 600
    visible: true
    title: qsTr("Graph Node Drawer - Canvas Implementation")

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
                    text: "Graph Visualization (Canvas)"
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
                            var ctx = getContext("2d")
                            ctx.clearRect(0, 0, width, height)
                            
                            if (!nodes || nodes.length === 0) return
                            
                            // Calculate bounds for auto-scaling
                            var minX = Math.min.apply(null, nodes.map(function(n) { return n.x }))
                            var maxX = Math.max.apply(null, nodes.map(function(n) { return n.x }))
                            var minY = Math.min.apply(null, nodes.map(function(n) { return n.y }))
                            var maxY = Math.max.apply(null, nodes.map(function(n) { return n.y }))
                            
                            // Add padding and handle single point case
                            var padding = 60
                            var rangeX = maxX - minX || 100
                            var rangeY = maxY - minY || 100
                            
                            var scaleX = (width - padding * 2) / rangeX
                            var scaleY = (height - padding * 2) / rangeY
                            
                            // Use same scale for both axes to maintain aspect ratio
                            var scale = Math.min(scaleX, scaleY)
                            
                            // Center the graph
                            var offsetX = (width - rangeX * scale) / 2
                            var offsetY = (height - rangeY * scale) / 2
                            
                            // Transform coordinates
                            function transformX(x) {
                                return offsetX + (x - minX) * scale
                            }
                            
                            function transformY(y) {
                                return height - (offsetY + (y - minY) * scale)
                            }
                            
                            // Calculate tick spacing
                            var tickCountX = 10
                            var tickCountY = 8
                            var tickSpacingX = rangeX / tickCountX
                            var tickSpacingY = rangeY / tickCountY
                            
                            // Draw gridlines for each tick
                            ctx.strokeStyle = "#f0f0f0"
                            ctx.lineWidth = 1
                            
                            // Vertical gridlines
                            for (var i = 0; i <= tickCountX; i++) {
                                var x = minX + i * tickSpacingX
                                var screenX = transformX(x)
                                
                                ctx.beginPath()
                                ctx.moveTo(screenX, offsetY)
                                ctx.lineTo(screenX, height - offsetY)
                                ctx.stroke()
                            }
                            
                            // Horizontal gridlines
                            for (var i = 0; i <= tickCountY; i++) {
                                var y = minY + i * tickSpacingY
                                var screenY = transformY(y)
                                
                                ctx.beginPath()
                                ctx.moveTo(offsetX, screenY)
                                ctx.lineTo(width - offsetX, screenY)
                                ctx.stroke()
                            }
                            
                            // Draw X and Y axis lines
                            ctx.strokeStyle = "#333333"
                            ctx.lineWidth = 2
                            
                            // X-axis
                            ctx.beginPath()
                            ctx.moveTo(offsetX, height - offsetY)
                            ctx.lineTo(width - offsetX, height - offsetY)
                            ctx.stroke()
                            
                            // Y-axis
                            ctx.beginPath()
                            ctx.moveTo(offsetX, offsetY)
                            ctx.lineTo(offsetX, height - offsetY)
                            ctx.stroke()
                            
                            // Draw tick labels on X-axis
                            ctx.fillStyle = "#666666"
                            ctx.font = "10px Arial"
                            ctx.textAlign = "center"
                            
                            for (var i = 0; i <= tickCountX; i++) {
                                var value = minX + i * tickSpacingX
                                var screenX = transformX(value)
                                ctx.fillText(value.toFixed(1), screenX, height - offsetY + 20)
                            }
                            
                            // Draw tick labels on Y-axis
                            ctx.textAlign = "right"
                            for (var i = 0; i <= tickCountY; i++) {
                                var value = minY + i * tickSpacingY
                                var screenY = transformY(value)
                                ctx.fillText(value.toFixed(1), offsetX - 10, screenY + 4)
                            }
                            
                            // Draw connecting lines between nodes (from first to last)
                            if (nodes.length > 1) {
                                ctx.strokeStyle = "#2196f3"
                                ctx.lineWidth = 3
                                ctx.beginPath()
                                
                                var firstPoint = true
                                for (var j = 0; j < nodes.length; j++) {
                                    var node = nodes[j]
                                    var x = transformX(node.x)
                                    var y = transformY(node.y)
                                    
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
                            for (var i = 0; i < nodes.length; i++) {
                                var node = nodes[i]
                                var x = transformX(node.x)
                                var y = transformY(node.y)
                                
                                // Node circle
                                ctx.beginPath()
                                ctx.arc(x, y, 8, 0, 2 * Math.PI)
                                ctx.fillStyle = "#ff5722"
                                ctx.fill()
                                ctx.strokeStyle = "#d84315"
                                ctx.lineWidth = 2
                                ctx.stroke()
                                
                                // Node index
                                ctx.fillStyle = "white"
                                ctx.font = "bold 10px Arial"
                                ctx.textAlign = "center"
                                ctx.fillText(i.toString(), x, y + 3)
                                
                                // Node coordinates label
                                ctx.fillStyle = "#333"
                                ctx.font = "bold 9px Arial"
                                ctx.fillText("(" + node.x + ", " + node.y + ")", x, y - 15)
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
        var nodes = []
        
        try {
            var lines = inputArea.text.split('\n')
            
            for (var i = 0; i < lines.length; i++) {
                var line = lines[i].trim()
                if (line === "") continue
                
                var parts = line.split(',')
                if (parts.length !== 2) {
                    throw new Error("Line " + (i + 1) + ": Expected format 'x,y', got '" + line + "'")
                }
                
                var x = parseFloat(parts[0].trim())
                var y = parseFloat(parts[1].trim())
                
                if (isNaN(x) || isNaN(y)) {
                    throw new Error("Line " + (i + 1) + ": Invalid numbers in '" + line + "'")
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
