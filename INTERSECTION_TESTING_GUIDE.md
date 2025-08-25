# Panduan Testing Line Intersection Detection

## Quick Start untuk Test Intersection

### 1. Data Test Case yang Menghasilkan Intersection

#### Test Case 1: Simple Cross (X Pattern)

```
Input coordinates (copy paste ke application):
0,0
20,20
0,20
20,0
```

**Expected Result:**

- 4 nodes forming square corners
- 2 edges: diagonal lines forming an X
- 1 intersection point at center (10, 10)
- Console output: "Intersection at (10.00, 10.00) between Edge(0.00,0.00 -> 20.00,20.00) and Edge(0.00,20.00 -> 20.00,0.00)"

#### Test Case 2: Plus Sign (+)

```
10,0
10,20
0,10
20,10
```

**Expected Result:**

- 4 nodes forming plus pattern
- 2 edges: horizontal and vertical lines
- 1 intersection point at center (10, 10)

#### Test Case 3: Complex Grid Pattern

```
0,0
10,0
20,0
0,10
10,10
20,10
0,20
10,20
20,20
```

**Expected Result:**

- 9 nodes in 3x3 grid
- Multiple edges connecting consecutive nodes
- Several intersection points where edges cross

### 2. Langkah-langkah Testing

#### Step 1: Launch Application

```bash
cd C:\Pranala\Graph\CreateGraphQSGGeometryNode\build\Desktop_Qt_6_9_1_MinGW_64_bit-Debug
& "appCreateGraphQSGGeometryNode.exe"
```

#### Step 2: Input Test Data

1. Clear existing data dengan tombol "Clear"
2. Copy paste salah satu test case di atas ke text area
3. Click "Draw Graph"

#### Step 3: Observe Results

1. **Visual**: Lihat titik merah kecil di posisi intersection
2. **Console**: Check terminal/console untuk log output
3. **Interaction**: Test zoom in/out, intersection points harus tetap visible

### 3. Expected Console Output Examples

#### untuk Test Case 1 (Simple Cross):

```
Intersection at (10.00, 10.00) between Edge(0.00,0.00 -> 20.00,20.00) and Edge(0.00,20.00 -> 20.00,0.00)
```

#### untuk Test Case 2 (Plus Sign):

```
Intersection at (10.00, 10.00) between Edge(10.00,0.00 -> 10.00,20.00) and Edge(0.00,10.00 -> 20.00,10.00)
```

#### untuk Complex Grid (multiple intersections):

```
Intersection at (5.00, 5.00) between Edge(...) and Edge(...)
Intersection at (15.00, 5.00) between Edge(...) and Edge(...)
Intersection at (5.00, 15.00) between Edge(...) and Edge(...)
... (more intersections)
```

### 4. Visual Verification Checklist

#### ✅ Intersection Points Should:

- Appear as small red circles (radius ~5 pixels)
- Be positioned exactly at line crossing points
- Scale with zoom level
- Be visible on top of edges and nodes

#### ✅ Console Logging Should:

- Show coordinate with 2 decimal precision
- Include both edge start/end coordinates
- Appear only when actual intersections exist
- Not duplicate same intersection

### 5. Advanced Test Cases

#### Test Case 4: Near Miss (No Intersection)

```
0,0
10,5
0,10
10,15
```

**Expected**: No intersection points, no console output

#### Test Case 5: Shared Endpoint (No Intersection)

```
0,0
10,10
20,0
```

**Expected**: No intersection (edges share common node)

#### Test Case 6: Parallel Lines (No Intersection)

```
0,0
10,0
0,5
10,5
```

**Expected**: No intersection points

### 6. Performance Testing

#### Large Dataset Test:

1. Click "Generate Nodes" button
2. Set node count to 100-500
3. Click Generate
4. Observe intersection detection with many edges
5. Check console for multiple intersection outputs

#### Zoom Testing:

1. Use existing intersection points
2. Zoom in (mouse wheel up or + button)
3. Verify intersection points scale correctly
4. Zoom out, verify points remain visible

### 7. Debugging Tips

#### If No Intersection Points Visible:

1. Check console for intersection messages
2. Verify edges are actually crossing (not just touching)
3. Try simpler test case (Simple Cross)
4. Check zoom level (might be too small to see)

#### If Too Many Intersections:

1. Console might show many intersection messages
2. This is normal for complex graphs with many crossing edges
3. Use simpler test cases to verify accuracy

#### If Console Output Missing:

1. Make sure you're looking at the right terminal/console window
2. Intersections only log when edges actually cross within segments
3. Adjacent edges (sharing nodes) don't count as intersections

### 8. Feature Verification

#### Core Algorithm Test:

```cpp
// This is what happens internally:
// For edges (0,0) -> (20,20) and (0,20) -> (20,0)
// Algorithm calculates intersection at (10,10)
// Renders red circle at screen coordinates for (10,10)
// Logs detailed information to console
```

#### Expected Behavior:

- ✅ Accurate mathematical intersection calculation
- ✅ Proper world-to-screen coordinate conversion
- ✅ Efficient pairwise edge comparison
- ✅ Skip adjacent edges (sharing nodes)
- ✅ Zoom-adaptive visual rendering
- ✅ Comprehensive console logging

Program sudah ready untuk comprehensive intersection testing!
