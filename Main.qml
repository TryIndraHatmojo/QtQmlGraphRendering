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
                        text: "0,0\n20,0\n20,20\n0,20\n10,10\n10,30\n30,10\n30,30"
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
                        
                        // Connect to click signals
                        onNodeClicked: function(x, y) {
                            clickInfoDialog.title = "Node Clicked"
                            clickInfoDialog.message = "Node clicked at (" + x.toFixed(2) + ", " + y.toFixed(2) + ")"
                            clickInfoDialog.open()
                        }
                        
                        onEdgeClicked: function(startX, startY, endX, endY) {
                            clickInfoDialog.title = "Edge Clicked"
                            clickInfoDialog.message = "Edge clicked: Start(" + startX.toFixed(2) + ", " + startY.toFixed(2) + ") -> End(" + endX.toFixed(2) + ", " + endY.toFixed(2) + ")"
                            clickInfoDialog.open()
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

    // Dialog untuk menampilkan informasi klik
    Dialog {
        id: clickInfoDialog
        width: 400
        height: 150
        anchors.centerIn: parent
        modal: true
        
        property string message: ""

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 16
            spacing: 16

            Label {
                text: clickInfoDialog.message
                font.pixelSize: 14
                Layout.fillWidth: true
                wrapMode: Label.WordWrap
            }

            Button {
                text: "OK"
                Layout.preferredWidth: 80
                Layout.alignment: Qt.AlignCenter
                onClicked: clickInfoDialog.close()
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

    // Simple popup for click notifications
    Rectangle {
        id: simplePopup
        width: 400
        height: 120
        color: "#f0f0f0"
        border.color: "#333"
        border.width: 2
        radius: 8
        anchors.centerIn: parent
        visible: false
        z: 1000
        
        property string message: ""
        
        Text {
            id: popupText
            anchors.centerIn: parent
            text: simplePopup.message
            font.pixelSize: 14
            color: "#333"
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
            width: parent.width - 20
        }
        
        Rectangle {
            width: 60
            height: 30
            color: "#2196f3"
            radius: 4
            anchors.bottom: parent.bottom
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottomMargin: 10
            
            Text {
                anchors.centerIn: parent
                text: "OK"
                color: "white"
                font.pixelSize: 12
            }
            
            MouseArea {
                anchors.fill: parent
                onClicked: simplePopup.visible = false
            }
        }
        
        Timer {
            id: autoHideTimer
            interval: 5000
            onTriggered: simplePopup.visible = false
        }
        
        function showMessage(msg) {
            simplePopup.message = msg
            simplePopup.visible = true
            autoHideTimer.restart()
        }
    }

    // Connections untuk handle click events dari GraphRenderer
    Connections {
        target: graphRenderer
        
        function onNodeClicked(x, y) {
            simplePopup.showMessage("Node clicked at (" + x.toFixed(2) + ", " + y.toFixed(2) + ")")
        }
        
        function onEdgeClicked(startX, startY, endX, endY) {
            simplePopup.showMessage("Edge clicked:\nStart(" + startX.toFixed(2) + ", " + startY.toFixed(2) + ") -> End(" + endX.toFixed(2) + ", " + endY.toFixed(2) + ")")
        }
    }
}
