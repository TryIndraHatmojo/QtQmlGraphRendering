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
                        // Hapus custom background untuk menghindari style conflict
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
                        // Hapus custom background untuk menghindari style conflict
                    }

                    Button {
                        text: "Generate Nodes"
                        Layout.preferredWidth: 120
                        onClicked: generateNodesDialog.open()
                        // Hapus custom background untuk menghindari style conflict
                    }

                    Button {
                        text: "Draw Graph"
                        Layout.fillWidth: true
                        highlighted: true
                        onClicked: parseAndDrawNodes()
                        // Hapus custom background dan contentItem untuk menghindari style conflict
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
                        // Hapus custom background dan handle untuk menghindari style conflict
                        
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
                        // Hapus custom background untuk menghindari style conflict
                    }
                }

                Item {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true  // Penting: Mencegah GraphRenderer tembus keluar container
                    
                    Label {
                        text: "Graph will be displayed here"
                        
                        color: "#999"
                        
                        font.pixelSize: 14
                    }

                    GraphRenderer {
                        id: graphRenderer
                        // Positioning dengan margin kecil - top margin dikurangi drastis
                        anchors.fill: parent
                        anchors.centerIn: parent
                        anchors.leftMargin: 8      // 8px margin kiri
                        anchors.rightMargin: 8     // 8px margin kanan
                        anchors.bottomMargin: 8    // 8px margin bawah
                        anchors.topMargin: 4       // 4px margin atas (minimal)
                        
                        nodes: window.graphNodes
                        zoomLevel: window.zoomLevel
                        
                        gridColor: "#f0f0f0"
                        axisColor: "#333333"
                        lineColor: "#2196f3"
                        nodeColor: "#ff5722"
                        tickLabelColor: "#666666"
                        tickLabelSize: 10
                        Component.onCompleted: {
                            console.log(parent)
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
                    to: 2147483647  // Maximum 32-bit integer - no practical limit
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
                }

                Button {
                    text: "Generate"
                    Layout.fillWidth: true
                    highlighted: true
                    onClicked: {
                        generateRandomNodes(nodeCountSpinBox.value)
                        generateNodesDialog.close()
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

    // Generate random nodes function
    function generateRandomNodes(nodeCount) {
        window.errorMessage = ""
        let generatedText = ""
        
        try {
            // Range untuk generate node random
            let xMin = -100, xMax = 100
            let yMin = 0, yMax = 200
            
            for (let i = 0; i < nodeCount; i++) {
                let x = Math.random() * (xMax - xMin) + xMin
                let y = Math.random() * (yMax - yMin) + yMin
                
                // Format dengan 2 decimal places
                let xFormatted = x.toFixed(2)
                let yFormatted = y.toFixed(2)
                
                generatedText += `${xFormatted},${yFormatted}`
                
                // Tambah newline kecuali untuk node terakhir
                if (i < nodeCount - 1) {
                    generatedText += "\n"
                }
            }
            
            // Set text ke textarea
            inputArea.text = generatedText
            console.log(`Generated ${nodeCount} random nodes`)
            
        } catch (error) {
            window.errorMessage = `Failed to generate nodes: ${error.message}`
            console.log("Generate error:", error.message)
        }
    }
}
