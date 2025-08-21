# Graph Node Drawer - QSGGeometryNode Implementation

A high-performance Qt Quick application for drawing graphs using QSGGeometryNode for optimal rendering.

## Features

### **Resizable Two-Column Layout**

- **Left Column**: Input area for node coordinates
- **Right Column**: Graph visualization with QSGGeometryNode rendering
- **Resizable**: Drag the divider to resize columns
- **Responsive**: All content adapts to column width changes

### **Input Section (Left Column)**

- **TextArea**: Enter node coordinates in `x,y` format (one pair per line)
- **Clear Button**: Reset input and graph
- **Draw Graph Button**: Parse input and visualize the graph
- **Error Display**: Shows parsing errors with line numbers
- **Node Counter**: Displays current number of nodes

### **Advanced Graph Visualization (Right Column)**

- **Complete QSGGeometryNode Pipeline**: All rendering elements use hardware-accelerated geometry nodes
- **QSGGeometryNode Grid**: Grid lines rendered using line geometry with optimal GPU performance
- **QSGGeometryNode Axis**: X and Y axis lines implemented as dedicated geometry nodes
- **QSGGeometryNode Tick Labels**: Text labels rendered to textures and displayed via QSGSimpleTextureNode
- **Sequential Node Connections**: Blue lines connecting nodes using line strip geometry
- **Hardware-Rendered Nodes**: Circular nodes created with triangle fan geometry for smooth appearance
- **Auto-scaling**: Graph automatically fits the available space with proper aspect ratio
- **High Performance**: Complete Qt Scene Graph integration for maximum GPU utilization

## Usage Example

### Input Format:

```
0,0
10,20
20,40
30,60
40,80
```

### Advanced Features:

1. **Hardware Acceleration**: Uses QSGGeometryNode for optimal performance
2. **Professional Visualization**: Proper axis lines, tick labels, and grid
3. **Sequential Node Connection**: Lines connect nodes from first to last input
4. **Dynamic Scaling**: Automatically adjusts to data range
5. **Real-time Updates**: Instant visualization on input changes

## Technical Implementation

### **QSGGeometryNode Architecture:**

1. **GraphRenderer Class (C++)**

   - Custom QQuickItem with QSGGeometryNode implementation
   - Hardware-accelerated rendering using Qt Scene Graph
   - Separate geometry nodes for grid, axis, lines, and nodes
   - Efficient vertex buffer management

2. **Key Components:**

   - **Grid Node**: Creates uniform grid lines using QSGGeometry with line drawing mode
   - **Axis Node**: Draws X and Y axis lines with proper styling using dedicated geometry
   - **Tick Labels Node**: Renders text to pixmaps, converts to textures, displays via QSGSimpleTextureNode
   - **Graph Line Node**: Connects nodes with line strip geometry for optimal performance
   - **Nodes Node**: Renders circular nodes using triangle geometry with smooth appearance

3. **Performance Optimizations:**
   - Scene graph batching for optimal GPU usage
   - Minimal geometry updates on data changes
   - Efficient coordinate transformation algorithms

### **Key Design Decisions:**

1. **QSGGeometryNode over Canvas**

   - Hardware acceleration vs software rendering
   - Better performance for complex graphs
   - Professional graphics quality

2. **Modular Rendering**

   - Separate nodes for different visual elements
   - Independent styling and updates
   - Clean separation of concerns

3. **Dynamic Scaling Algorithm**

   - Maintains aspect ratio
   - Auto-calculates optimal tick spacing
   - Centers graph with proper margins

4. **Hybrid QML/C++ Architecture**
   - C++ for performance-critical rendering
   - QML for UI controls and layout
   - Clean property-based interface

### **Code Structure:**

- **main.cpp**: Application entry and type registration
- **graphrenderer.h/cpp**: QSGGeometryNode implementation
- **Main.qml**: UI layout with GraphRenderer integration
- **CMakeLists.txt**: Build configuration

### **Rendering Pipeline:**

1. Parse input coordinates
2. Calculate data bounds and scaling factors
3. Generate geometry for grid, axis, lines, and nodes
4. Update QSGGeometryNode vertices
5. Apply materials and render to screen

## Building

```bash
cd build/Desktop_Qt_6_9_1_MinGW_64_bit-Debug
ninja
./appCreateGraphQSGGeometryNode.exe
```

## Dependencies

- Qt 6.9+
- QtQuick (Scene Graph)
- QtQuick.Controls
- QtQuick.Layouts
- OpenGL (via Qt Scene Graph)

## Performance Benefits

- **Hardware Acceleration**: Leverages GPU for rendering
- **Efficient Updates**: Only regenerates geometry when needed
- **Scalable**: Handles large datasets without performance degradation
- **Smooth Interaction**: Responsive UI with real-time updates
