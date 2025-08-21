# Graph Node Drawer - QPainter Implementation

## Overview

This application now uses **QPainter** (C++) through **QSGGeometryNode** for hardware-accelerated graph rendering, replacing the previous Canvas implementation.

## Technical Implementation

### C++ Components

#### GraphRenderer Class (`graphrenderer.h/.cpp`)

- **Base Class**: `QQuickItem` with custom `QSGGeometryNode` rendering
- **Hardware Acceleration**: Uses Qt's Scene Graph for GPU-accelerated rendering
- **Rendering Pipeline**: Custom `updatePaintNode()` implementation

### Key Features Implemented

#### 1. Graph Drawing (QPainter/QSGGeometryNode)

- **Connected Nodes**: Draws lines connecting nodes from first to last based on textarea input
- **Node Visualization**: Circular nodes with index labels and coordinate display
- **Adaptive Sizing**: Node size scales with zoom level
- **Hardware Accelerated**: Uses QSGGeometry for optimal performance

#### 2. Axis Lines (QPainter/QSGGeometryNode)

- **X-Axis**: Horizontal axis line at bottom of graph area
- **Y-Axis**: Vertical axis line at left of graph area
- **Dynamic Positioning**: Axes automatically position based on data bounds
- **Zoom Responsive**: Axis rendering adapts to zoom level

#### 3. Tick Labels (QPainter/QSGGeometryNode)

- **X-Axis Labels**: Numerical values below X-axis
- **Y-Axis Labels**: Numerical values left of Y-axis
- **Font Scaling**: Text size adapts to zoom level (8px-16px range)
- **Visibility Control**: Labels hidden at very low zoom levels (< 0.3x)
- **Texture-based Rendering**: Uses `QSGSimpleTextureNode` for efficient text rendering

#### 4. Gridlines (QPainter/QSGGeometryNode)

- **Grid Pattern**: Vertical and horizontal gridlines at each tick position
- **Adaptive Density**: Grid count adjusts based on zoom level to prevent overcrowding
- **Performance Optimized**: Uses `QSGGeometry::DrawLines` for efficient rendering

#### 5. Zoom Functionality (QPainter/QSGGeometryNode)

- **Zoom Range**: 10% to 500% (0.1x to 5.0x)
- **Real-time Updates**: Graph re-renders immediately on zoom changes
- **Element Scaling**: All elements (nodes, lines, text) scale proportionally
- **Performance**: Hardware-accelerated scaling through Scene Graph

## Properties and Customization

### GraphRenderer Properties

```qml
GraphRenderer {
    nodes: [...] // Array of {x, y} coordinate objects
    zoomLevel: 1.0 // Zoom multiplier (0.1 - 5.0)

    // Visual Customization
    gridColor: "#f0f0f0"
    axisColor: "#333333"
    lineColor: "#2196f3"
    nodeColor: "#ff5722"
    tickLabelColor: "#666666"
    tickLabelSize: 10
}
```

### Zoom Controls

- **Slider**: Smooth zoom control with visual feedback
- **Percentage Display**: Shows current zoom as percentage
- **Reset Button**: Quick return to 100% zoom
- **Keyboard**: Can be extended to support keyboard shortcuts

## Performance Advantages

### QSGGeometryNode vs Canvas

- **Hardware Acceleration**: GPU rendering vs CPU Canvas drawing
- **Memory Efficiency**: Scene graph optimization vs frequent canvas redraws
- **Scalability**: Better performance with large datasets
- **Frame Rate**: Consistent 60fps rendering capability

### Zoom Performance

- **Scene Graph Caching**: Qt caches geometry when possible
- **Selective Updates**: Only zoom-affected properties trigger re-rendering
- **Efficient Text Rendering**: Texture-based text vs Canvas text drawing

## Usage Instructions

1. **Input Data**: Enter (x,y) coordinates in left textarea, one per line
2. **Draw Graph**: Click "Draw Graph" to render with QPainter
3. **Zoom Control**: Use slider to zoom in/out (10% - 500%)
4. **Reset Zoom**: Click "Reset" to return to 100%
5. **Real-time Updates**: All changes are immediately reflected

## Technical Details

### Coordinate System

- **Data Space**: Original coordinate values from input
- **Screen Space**: Transformed coordinates for rendering
- **Zoom Application**: Scale factor applied during transformation
- **Center Alignment**: Graph automatically centers in available space

### Rendering Order

1. **Grid Lines**: Background grid pattern
2. **Axis Lines**: X and Y axis lines
3. **Tick Labels**: Numeric labels on axes
4. **Graph Lines**: Connecting lines between nodes
5. **Nodes**: Circular node markers with labels

### Memory Management

- **Automatic Cleanup**: Qt's Scene Graph handles memory management
- **Node Reuse**: Geometry nodes are reused when possible
- **Texture Caching**: Text textures are efficiently managed

## Build Requirements

- Qt 6.9+
- MinGW 64-bit compiler
- CMake build system
- Hardware supporting OpenGL/DirectX for acceleration

This implementation provides professional-grade graph visualization with hardware acceleration, smooth zoom functionality, and optimal performance for large datasets.
