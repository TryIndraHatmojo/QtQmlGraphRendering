# Zoom Functionality

The Graph Node Drawer now includes zoom functionality for better graph visualization.

## Features Added

### Zoom Controls

- **Zoom Slider**: Located between the title and the graph canvas
- **Zoom Range**: 10% to 500% (0.1x to 5.0x)
- **Step Size**: 10% increments
- **Real-time Updates**: Graph updates immediately when zoom changes

### Zoom Behavior

- **Scale Multiplication**: The zoom level multiplies the base auto-calculated scale
- **Aspect Ratio**: Maintains proportional scaling for both X and Y axes
- **Center Focus**: Graph remains centered during zoom operations

### Visual Improvements

- **Dynamic Node Size**: Node radius scales with zoom level (min 4px, max varies)
- **Dynamic Line Width**: Connection lines and node borders scale with zoom
- **Adaptive Text**: Text labels scale with zoom and hide at low zoom levels
  - Node indices visible at zoom ≥ 50%
  - Coordinate labels visible at zoom ≥ 80%
- **Adaptive Grid**: Tick count adjusts based on zoom level to prevent overcrowding
- **Boundary Clipping**: Elements outside canvas bounds are not rendered for performance

### UI Controls

- **Reset Button**: Quickly return to 100% zoom
- **Percentage Display**: Shows current zoom level as percentage
- **Responsive Slider**: Smooth interaction with visual feedback

## Usage

1. Load your node data in the left panel
2. Click "Draw Graph" to generate the visualization
3. Use the zoom slider to zoom in/out
4. Click "Reset" to return to 100% zoom

## Technical Implementation

- Canvas-based rendering with zoom-aware coordinate transformation
- Performance optimized with visibility culling
- Maintains graph centering and proportional scaling
- Zoom level stored as application property for consistency
