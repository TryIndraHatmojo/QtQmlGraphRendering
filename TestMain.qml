import QtQuick
import QtQuick.Controls
import CreateGraphQSGGeometryNode

ApplicationWindow {
    id: window
    width: 900
    height: 600
    visible: true
    title: "Test Graph Click Detection"

    property var testNodes: [
        {"x": 0, "y": 0},
        {"x": 10, "y": 20},
        {"x": 20, "y": 40},
        {"x": 30, "y": 60}
    ]

    Rectangle {
        anchors.fill: parent
        color: "white"

        Text {
            id: statusText
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.margins: 10
            text: "Click on nodes or edges to test detection"
            font.pixelSize: 16
        }

        GraphRenderer {
            id: graphRenderer
            anchors.fill: parent
            anchors.topMargin: 50
            
            nodes: window.testNodes
            zoomLevel: 1.0
            
            gridColor: "#f0f0f0"
            axisColor: "#333333"
            lineColor: "#2196f3"
            nodeColor: "#ff5722"
            tickLabelColor: "#666666"
            
            onNodeClicked: function(x, y) {
                statusText.text = "Node clicked at (" + x.toFixed(2) + ", " + y.toFixed(2) + ")"
                console.log("Node clicked at coordinates:", x, y)
            }
            
            onEdgeClicked: function(startX, startY, endX, endY) {
                statusText.text = "Edge clicked: Start(" + startX.toFixed(2) + ", " + startY.toFixed(2) + ") -> End(" + endX.toFixed(2) + ", " + endY.toFixed(2) + ")"
                console.log("Edge clicked - Start:", startX, startY, "End:", endX, endY)
            }
        }
        
        // Simple popup for testing
        Rectangle {
            id: popup
            width: 300
            height: 100
            color: "lightblue"
            border.color: "darkblue"
            border.width: 2
            anchors.centerIn: parent
            visible: false
            
            Text {
                id: popupText
                anchors.centerIn: parent
                text: ""
                font.pixelSize: 14
            }
            
            MouseArea {
                anchors.fill: parent
                onClicked: popup.visible = false
            }
            
            function showMessage(message) {
                popupText.text = message
                popup.visible = true
                hideTimer.restart()
            }
            
            Timer {
                id: hideTimer
                interval: 3000
                onTriggered: popup.visible = false
            }
        }
        
        Connections {
            target: graphRenderer
            
            function onNodeClicked(x, y) {
                popup.showMessage("Node clicked at (" + x.toFixed(2) + ", " + y.toFixed(2) + ")")
            }
            
            function onEdgeClicked(startX, startY, endX, endY) {
                popup.showMessage("Edge clicked:\nStart(" + startX.toFixed(2) + ", " + startY.toFixed(2) + ") -> End(" + endX.toFixed(2) + ", " + endY.toFixed(2) + ")")
            }
        }
    }
}
