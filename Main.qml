import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Dialogs
import GraphRenderer 1.0

ApplicationWindow {
    id: window
    width: 900
    height: 600
    visible: true
    title: qsTr("Graph Node Drawer")

    property string errorMessage: ""
    property var graphNodes: []
    property var graphEdges: []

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
                        text: "0,5\n10,10\n20,15\n30,20\n40,25\n5,0\n15,5\n25,10\n35,15"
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
                        Layout.preferredWidth: 60
                        onClicked: {
                            inputArea.text = ""
                            window.errorMessage = ""
                            window.graphNodes = []
                            window.graphEdges = []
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
                        Layout.preferredWidth: 110
                        onClicked: generateDialog.open()

                        background: Rectangle {
                            color: parent.pressed ? "#4caf50" : parent.hovered ? "#66bb6a" : "#5bb75b"
                            border.color: "#388e3c"
                            border.width: 1
                            radius: 4
                        }

                        contentItem: Text {
                            text: parent.text
                            color: "white"
                            font.bold: true
                            font.pixelSize: 11
                            horizontalAlignment: Text.AlignHCenter
                            verticalAlignment: Text.AlignVCenter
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
                          `Nodes: ${window.graphNodes.length}, Edges: ${window.graphEdges.length}` : ""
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

                    GraphRenderer {
                        id: graphRenderer
                        anchors.fill: parent
                        anchors.margins: 8
                        nodes: window.graphNodes
                        edges: window.graphEdges || []
                        gridColor: "#f0f0f0"
                        axisColor: "#333333"
                        lineColor: "#2196f3"
                        nodeColor: "#ff5722"
                        tickLabelColor: "#666666"
                        tickLabelSize: 10
                        yAxisBase: 0  // 🔧 FIXED: Use 0 untuk proper centering dan display
                        nodeRadius: 6
                        
                        // 🔧 ZOOM: Default zoom properties
                        zoomFactor: 1.0
                        panOffset: Qt.point(0, 0)
                        
                        // Handle node click events
                        onNodeClicked: function(x, y, nodeIndex) {
                            nodeInfoPopup.show(x, y, nodeIndex)
                        }
                        
                        // Handle edge click events
                        onEdgeClicked: function(x1, y1, x2, y2, edgeIndex) {
                            edgeInfoPopup.show(x1, y1, x2, y2, edgeIndex)
                        }
                        
                        // 🔧 FORCE INITIAL RENDERING: Ensure proper initialization
                        Component.onCompleted: {
                            // Force initial update after component is fully loaded
                            Qt.callLater(() => {
                                update()
                            })
                        }
                        
                        // 🔧 RESPONSIVE: Force update on size changes
                        onWidthChanged: Qt.callLater(() => update())
                        onHeightChanged: Qt.callLater(() => update())
                    }
                    
                    // 🔧 ZOOM: Zoom Controls Overlay
                    Rectangle {
                        anchors.top: parent.top
                        anchors.right: parent.right
                        anchors.margins: 12
                        width: 120
                        height: 90
                        color: "white"
                        border.color: "#ccc"
                        border.width: 1
                        radius: 6
                        opacity: 0.9
                        
                        Column {
                            anchors.centerIn: parent
                            spacing: 6
                            
                            Text {
                                text: "Zoom Controls"
                                font.pixelSize: 10
                                font.bold: true
                                color: "#333"
                                anchors.horizontalCenter: parent.horizontalCenter
                            }
                            
                            Row {
                                spacing: 4
                                anchors.horizontalCenter: parent.horizontalCenter
                                
                                Button {
                                    text: "+"
                                    width: 24
                                    height: 24
                                    font.pixelSize: 12
                                    font.bold: true
                                    onClicked: graphRenderer.zoomFactor = Math.min(10.0, graphRenderer.zoomFactor + 0.2)
                                }
                                
                                Button {
                                    text: "−"
                                    width: 24
                                    height: 24
                                    font.pixelSize: 12
                                    font.bold: true
                                    onClicked: graphRenderer.zoomFactor = Math.max(0.1, graphRenderer.zoomFactor - 0.2)
                                }
                                
                                Button {
                                    text: "Reset"
                                    width: 40
                                    height: 24
                                    font.pixelSize: 9
                                    onClicked: {
                                        graphRenderer.zoomFactor = 1.0
                                        graphRenderer.panOffset = Qt.point(0, 0)
                                    }
                                }
                            }
                            
                            Text {
                                text: `Zoom: ${(graphRenderer.zoomFactor * 100).toFixed(0)}%`
                                font.pixelSize: 9
                                color: "#666"
                                anchors.horizontalCenter: parent.horizontalCenter
                            }
                        }
                    }

                    // Node Info Popup
                    Rectangle {
                        id: nodeInfoPopup
                        width: 180
                        height: 80
                        color: "#2c3e50"
                        border.color: "#34495e"
                        border.width: 2
                        radius: 8
                        visible: false
                        z: 1000
                        
                        property real nodeX: 0
                        property real nodeY: 0
                        property int nodeIndex: -1
                        
                        function show(x, y, index) {
                            nodeX = x
                            nodeY = y
                            nodeIndex = index
                            visible = true
                            hideTimer.restart()
                        }
                        
                        // Auto-hide timer
                        Timer {
                            id: hideTimer
                            interval: 3000
                            onTriggered: nodeInfoPopup.visible = false
                        }
                        
                        Column {
                            anchors.centerIn: parent
                            spacing: 4
                            
                            Text {
                                text: "Node " + (nodeInfoPopup.nodeIndex + 1)
                                color: "#ecf0f1"
                                font.bold: true
                                font.pixelSize: 12
                                anchors.horizontalCenter: parent.horizontalCenter
                            }
                            
                            Text {
                                text: "X: " + nodeInfoPopup.nodeX.toFixed(2)
                                color: "#bdc3c7"
                                font.pixelSize: 11
                                anchors.horizontalCenter: parent.horizontalCenter
                            }
                            
                            Text {
                                text: "Y: " + nodeInfoPopup.nodeY.toFixed(2)
                                color: "#bdc3c7"
                                font.pixelSize: 11
                                anchors.horizontalCenter: parent.horizontalCenter
                            }
                        }
                        
                        // Close button
                        Rectangle {
                            anchors.top: parent.top
                            anchors.right: parent.right
                            anchors.margins: 4
                            width: 16
                            height: 16
                            color: "#e74c3c"
                            radius: 8
                            
                            Text {
                                anchors.centerIn: parent
                                text: "×"
                                color: "white"
                                font.bold: true
                                font.pixelSize: 10
                            }
                            
                            MouseArea {
                                anchors.fill: parent
                                onClicked: nodeInfoPopup.visible = false
                            }
                        }
                    }
                    
                    // Edge Info Popup
                    Rectangle {
                        id: edgeInfoPopup
                        width: 200
                        height: 100
                        color: "#8e44ad"
                        border.color: "#9b59b6"
                        border.width: 2
                        radius: 8
                        visible: false
                        z: 1000
                        
                        property real startX: 0
                        property real startY: 0
                        property real endX: 0
                        property real endY: 0
                        property int edgeIndex: -1
                        
                        function show(x1, y1, x2, y2, index) {
                            startX = x1
                            startY = y1
                            endX = x2
                            endY = y2
                            edgeIndex = index
                            visible = true
                            edgeHideTimer.restart()
                        }
                        
                        // Auto-hide timer
                        Timer {
                            id: edgeHideTimer
                            interval: 3000
                            onTriggered: edgeInfoPopup.visible = false
                        }
                        
                        Column {
                            anchors.centerIn: parent
                            spacing: 4
                            
                            Text {
                                text: "Edge " + (edgeInfoPopup.edgeIndex + 1)
                                color: "#ecf0f1"
                                font.bold: true
                                font.pixelSize: 12
                                anchors.horizontalCenter: parent.horizontalCenter
                            }
                            
                            Text {
                                text: "Start: (" + edgeInfoPopup.startX.toFixed(2) + ", " + edgeInfoPopup.startY.toFixed(2) + ")"
                                color: "#bdc3c7"
                                font.pixelSize: 10
                                anchors.horizontalCenter: parent.horizontalCenter
                            }
                            
                            Text {
                                text: "End: (" + edgeInfoPopup.endX.toFixed(2) + ", " + edgeInfoPopup.endY.toFixed(2) + ")"
                                color: "#bdc3c7"
                                font.pixelSize: 10
                                anchors.horizontalCenter: parent.horizontalCenter
                            }
                        }
                        
                        // Close button
                        Rectangle {
                            anchors.top: parent.top
                            anchors.right: parent.right
                            anchors.margins: 4
                            width: 16
                            height: 16
                            color: "#e74c3c"
                            radius: 8
                            
                            Text {
                                anchors.centerIn: parent
                                text: "×"
                                color: "white"
                                font.bold: true
                                font.pixelSize: 10
                            }
                            
                            MouseArea {
                                anchors.fill: parent
                                onClicked: edgeInfoPopup.visible = false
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

    // Generate Nodes Dialog
    Dialog {
        id: generateDialog
        title: "Generate Nodes"
        width: 300
        height: 200
        anchors.centerIn: parent
        modal: true
        standardButtons: Dialog.Ok | Dialog.Cancel

        ColumnLayout {
            anchors.fill: parent
            spacing: 16

            Label {
                text: "How many nodes do you want to generate?"
                Layout.fillWidth: true
                font.pixelSize: 12
            }

            RowLayout {
                Layout.fillWidth: true
                spacing: 8

                Label {
                    text: "Number of nodes:"
                    font.pixelSize: 11
                }

                SpinBox {
                    id: nodeCountSpinBox
                    Layout.fillWidth: true
                    from: 1
                    to: 2147483647  // Maximum int value (no limit)
                    value: 5000
                    stepSize: 100
                    editable: true

                    textFromValue: function(value, locale) {
                        return Number(value).toLocaleString(locale, 'f', 0)
                    }

                    valueFromText: function(text, locale) {
                        return Number.fromLocaleString(locale, text)
                    }
                }
            }

            Label {
                text: "Nodes will be generated with random coordinates"
                Layout.fillWidth: true
                font.pixelSize: 10
                color: "#666"
                wrapMode: Label.WordWrap
            }
        }

        onAccepted: {
            generateRandomNodes(nodeCountSpinBox.value)
        }
    }

    // Parse input and create nodes
    function parseAndDrawNodes() {
        window.errorMessage = ""
        let nodes = []
        let edges = []
        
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
            
            // Create some example edges connecting consecutive nodes and some random connections
            if (nodes.length > 1) {
                // Connect consecutive nodes
                for (let i = 0; i < nodes.length - 1; i++) {
                    edges.push({ from: i, to: i + 1 })
                }
                
                // Add some additional connections for demonstration
                if (nodes.length >= 4) {
                    edges.push({ from: 0, to: Math.floor(nodes.length / 2) })
                    edges.push({ from: Math.floor(nodes.length / 3), to: nodes.length - 1 })
                }
                
                if (nodes.length >= 6) {
                    edges.push({ from: 1, to: nodes.length - 2 })
                }
            }
            
            window.graphNodes = nodes
            window.graphEdges = edges
            
        } catch (error) {
            window.errorMessage = error.message
            console.log("Parse error:", error.message)
        }
    }

    // Generate random nodes function
    function generateRandomNodes(count) {
        window.errorMessage = ""
        let generatedText = ""
        
        try {
            // Generate random nodes
            for (let i = 0; i < count; i++) {
                // Generate random coordinates in range -100 to 100
                let x = Math.floor(Math.random() * 201) - 100  // -100 to 100
                let y = Math.floor(Math.random() * 201) - 100  // -100 to 100
                
                generatedText += x + "," + y
                if (i < count - 1) {
                    generatedText += "\n"
                }
            }
            
            // Set the generated text to input area
            inputArea.text = generatedText
            
            // Show success message temporarily
            window.errorMessage = ""
            console.log(`Successfully generated ${count} nodes`)
            
            // Automatically parse and draw the generated nodes
            parseAndDrawNodes()
            
        } catch (error) {
            window.errorMessage = "Error generating nodes: " + error.message
            console.log("Generate error:", error.message)
        }
    }
}
