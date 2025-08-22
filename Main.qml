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
                        text: "Generate Nodes"
                        Layout.preferredWidth: 120
                        onClicked: generateNodesDialog.open()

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
                        value: 1.0
                        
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
                            graphCanvas.requestPaint()
                        }
                    }

                    Label {
                        text: (zoomSlider.value * 100).toFixed(0) + "%"
                        font.pixelSize: 12
                        color: "#333"
                        Layout.preferredWidth: 40
                    }

                    Button {
                        text: "Reset"
                        Layout.preferredWidth: 60
                        onClicked: {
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
                            var scale = Math.min(scaleX, scaleY) * window.zoomLevel
                            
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
                            
                            // Calculate tick spacing (adjust for zoom)
                            var tickCountX = Math.max(5, Math.min(15, 10 / window.zoomLevel))
                            var tickCountY = Math.max(4, Math.min(12, 8 / window.zoomLevel))
                            var tickSpacingX = rangeX / tickCountX
                            var tickSpacingY = rangeY / tickCountY
                            
                            // Draw gridlines for each tick
                            ctx.strokeStyle = "#f0f0f0"
                            ctx.lineWidth = 1
                            
                            // Vertical gridlines
                            for (var i = 0; i <= tickCountX; i++) {
                                var x = minX + i * tickSpacingX
                                var screenX = transformX(x)
                                
                                if (screenX >= 0 && screenX <= width) {
                                    ctx.beginPath()
                                    ctx.moveTo(screenX, Math.max(0, offsetY))
                                    ctx.lineTo(screenX, Math.min(height, height - offsetY))
                                    ctx.stroke()
                                }
                            }
                            
                            // Horizontal gridlines
                            for (var i = 0; i <= tickCountY; i++) {
                                var y = minY + i * tickSpacingY
                                var screenY = transformY(y)
                                
                                if (screenY >= 0 && screenY <= height) {
                                    ctx.beginPath()
                                    ctx.moveTo(Math.max(0, offsetX), screenY)
                                    ctx.lineTo(Math.min(width, width - offsetX), screenY)
                                    ctx.stroke()
                                }
                            }
                            
                            // Draw X and Y axis lines
                            ctx.strokeStyle = "#333333"
                            ctx.lineWidth = 2
                            
                            // X-axis (only if visible)
                            var axisY = height - offsetY
                            if (axisY >= 0 && axisY <= height) {
                                ctx.beginPath()
                                ctx.moveTo(Math.max(0, offsetX), axisY)
                                ctx.lineTo(Math.min(width, width - offsetX), axisY)
                                ctx.stroke()
                            }
                            
                            // Y-axis (only if visible)
                            var axisX = offsetX
                            if (axisX >= 0 && axisX <= width) {
                                ctx.beginPath()
                                ctx.moveTo(axisX, Math.max(0, offsetY))
                                ctx.lineTo(axisX, Math.min(height, height - offsetY))
                                ctx.stroke()
                            }
                            
                            // Draw tick labels (only if readable at current zoom)
                            if (window.zoomLevel >= 0.3) {
                                ctx.fillStyle = "#666666"
                                ctx.font = Math.max(8, Math.min(12, 10 * window.zoomLevel)) + "px Arial"
                                ctx.textAlign = "center"
                                
                                // X-axis labels
                                for (var i = 0; i <= tickCountX; i++) {
                                    var value = minX + i * tickSpacingX
                                    var screenX = transformX(value)
                                    var labelY = height - offsetY + 20
                                    
                                    if (screenX >= 0 && screenX <= width && labelY >= 0 && labelY <= height) {
                                        ctx.fillText(value.toFixed(1), screenX, labelY)
                                    }
                                }
                                
                                // Y-axis labels
                                ctx.textAlign = "right"
                                for (var i = 0; i <= tickCountY; i++) {
                                    var value = minY + i * tickSpacingY
                                    var screenY = transformY(value)
                                    var labelX = offsetX - 10
                                    
                                    if (screenY >= 0 && screenY <= height && labelX >= 0) {
                                        ctx.fillText(value.toFixed(1), labelX, screenY + 4)
                                    }
                                }
                            }
                            
                            // Draw connecting lines between nodes (from first to last)
                            if (nodes.length > 1) {
                                ctx.strokeStyle = "#2196f3"
                                ctx.lineWidth = Math.max(1, 3 * window.zoomLevel)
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
                                
                                // Only draw if node is visible in canvas
                                if (x >= -20 && x <= width + 20 && y >= -20 && y <= height + 20) {
                                    var nodeRadius = Math.max(4, 8 * window.zoomLevel)
                                    
                                    // Node circle
                                    ctx.beginPath()
                                    ctx.arc(x, y, nodeRadius, 0, 2 * Math.PI)
                                    ctx.fillStyle = "#ff5722"
                                    ctx.fill()
                                    ctx.strokeStyle = "#d84315"
                                    ctx.lineWidth = Math.max(1, 2 * window.zoomLevel)
                                    ctx.stroke()
                                    
                                    // Only draw text if zoom is sufficient
                                    if (window.zoomLevel >= 0.5) {
                                        // Node index
                                        ctx.fillStyle = "white"
                                        ctx.font = "bold " + Math.max(8, 10 * window.zoomLevel) + "px Arial"
                                        ctx.textAlign = "center"
                                        ctx.fillText(i.toString(), x, y + 3 * window.zoomLevel)
                                        
                                        // Node coordinates label (only if zoom is high enough)
                                        if (window.zoomLevel >= 0.8) {
                                            ctx.fillStyle = "#333"
                                            ctx.font = "bold " + Math.max(7, 9 * window.zoomLevel) + "px Arial"
                                            ctx.fillText("(" + node.x + ", " + node.y + ")", x, y - 15 * window.zoomLevel)
                                        }
                                    }
                                }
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

    // Dialog untuk Generate Nodes
    Dialog {
        id: generateNodesDialog
        width: 300
        height: 200
        anchors.centerIn: parent
        title: "Generate Random Nodes"
        modal: true

        background: Rectangle {
            color: "white"
            border.color: "#ccc"
            border.width: 1
            radius: 8
        }

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 16
            spacing: 16

            Label {
                text: "How many nodes do you want to generate?"
                font.pixelSize: 14
                Layout.fillWidth: true
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 8

                Label {
                    text: "Number of nodes:"
                    font.pixelSize: 12
                }

                SpinBox {
                    id: nodeCountSpinBox
                    Layout.fillWidth: true
                    from: 1
                    to: 2147483647  // No practical limit - maximum 32-bit integer
                    stepSize: 1000  // Increased step for faster large value adjustment
                    value: 5000
                    editable: true

                    textFromValue: function(value, locale) {
                        return Number(value).toLocaleString(locale, 'f', 0)
                    }

                    valueFromText: function(text, locale) {
                        return Number.fromLocaleString(locale, text)
                    }
                }
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 8

                Button {
                    text: "Cancel"
                    Layout.preferredWidth: 80
                    onClicked: generateNodesDialog.close()

                    background: Rectangle {
                        color: parent.pressed ? "#e0e0e0" : parent.hovered ? "#f0f0f0" : "#ffffff"
                        border.color: "#ccc"
                        border.width: 1
                        radius: 4
                    }
                }

                Button {
                    text: "OK"
                    Layout.fillWidth: true
                    highlighted: true
                    onClicked: {
                        generateRandomNodes(nodeCountSpinBox.value)
                        generateNodesDialog.close()
                    }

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

    // Generate random nodes function - No maximum limit
    function generateRandomNodes(nodeCount) {
        window.errorMessage = ""
        var generatedText = ""
        
        try {
            // Range untuk generate node random
            var xMin = -100, xMax = 100
            var yMin = 0, yMax = 200
            
            for (var i = 0; i < nodeCount; i++) {
                var x = Math.random() * (xMax - xMin) + xMin
                var y = Math.random() * (yMax - yMin) + yMin
                
                // Format dengan 2 decimal places
                var xFormatted = x.toFixed(2)
                var yFormatted = y.toFixed(2)
                
                generatedText += xFormatted + "," + yFormatted
                
                // Tambah newline kecuali untuk node terakhir
                if (i < nodeCount - 1) {
                    generatedText += "\n"
                }
            }
            
            // Set text ke textarea
            inputArea.text = generatedText
            console.log("Generated " + nodeCount + " random nodes")
            
        } catch (error) {
            window.errorMessage = "Failed to generate nodes: " + error.message
            console.log("Generate error:", error.message)
        }
    }
}
