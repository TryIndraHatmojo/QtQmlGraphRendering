# Graph Node Drawer

A Qt Quick application for drawing graphs based on coordinate input.

## Features

### **Resizable Two-Column Layout**

- **Left Column**: Input area for node coordinates
- **Right Column**: Graph visualization
- **Resizable**: Drag the divider to resize columns
- **Responsive**: All content adapts to column width changes

### **Input Section (Left Column)**

- **TextArea**: Enter node coordinates in `x,y` format (one pair per line)
- **Clear Button**: Reset input and graph
- **Draw Graph Button**: Parse input and visualize the graph
- **Error Display**: Shows parsing errors with line numbers
- **Node Counter**: Displays current number of nodes

### **Graph Visualization (Right Column)**

- **Auto-scaling**: Graph automatically fits the available space
- **Grid Background**: Light grid for better visualization
- **Connected Lines**: Blue lines connecting nodes in sequence
- **Colored Nodes**: Orange circles with white index numbers
- **Coordinate Labels**: Shows (x,y) coordinates above each node
- **Aspect Ratio**: Maintains proper proportions

## Usage Example

### Input Format:

```
0,0
10,20
20,40
30,60
40,80
```

### Key Features:

1. **Resizable Columns**: Drag the vertical divider to adjust column widths
2. **Error Handling**: Invalid input shows specific error messages
3. **Auto-scaling**: Graph adapts to different coordinate ranges
4. **Interactive**: Real-time visualization updates

## Technical Implementation

### **Key Design Decisions:**

1. **SplitView for Resizable Columns**

   - Uses `QtQuick.Controls.SplitView` for smooth column resizing
   - Minimum widths prevent UI breakage
   - Responsive layout adapts to size changes

2. **Canvas for Graph Rendering**

   - Custom `Canvas` component for high-performance drawing
   - Auto-scaling algorithm maintains aspect ratio
   - Grid background for better visual reference

3. **Error Handling**

   - Validates input format line by line
   - Shows specific error messages with line numbers
   - Prevents crashes from invalid data

4. **Modern UI Design**
   - Clean, professional appearance
   - Color-coded elements (blue lines, orange nodes)
   - Proper spacing and typography

### **Code Structure:**

- **ApplicationWindow**: Main container
- **SplitView**: Resizable column layout
- **Left Column**: Input controls and validation
- **Right Column**: Canvas-based graph visualization
- **JavaScript Functions**: Input parsing and coordinate transformation

## Building

```bash
cd build/Desktop_Qt_6_9_1_MinGW_64_bit-Debug
ninja
./appCreateGraphQSGGeometryNode.exe
```

## Dependencies

- Qt 6.9+
- QtQuick
- QtQuick.Controls
- QtQuick.Layouts
