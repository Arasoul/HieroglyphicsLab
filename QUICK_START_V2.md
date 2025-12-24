# ?? **QUICK REFERENCE - PRIORITY 1 FEATURES**

## **What's New in v2.0**

### **Automatic Artifact Normalization**
Every OBJ file loaded is automatically:
1. **Centered** at world origin `(0, 0, 0)`
2. **Scaled uniformly** to fit 1.0 unit size
3. **Analyzed** for bounding box and dimensions

**Result**: All artifacts behave consistently regardless of original scale or position.

---

## **New Keyboard Controls**

| Key | Function | What It Does |
|-----|----------|--------------|
| **A** | Toggle Axes | Shows/hides reference coordinate axes (X, Y, Z) |
| **B** | Toggle Bounding Box | Shows/hides wireframe bounding box around artifact |
| **I** | Artifact Info | Prints detailed normalization statistics to console |

---

## **Console Output Example**

When you load a model, you'll see:
```
[INFO] King1 loaded (Vertices: 4523, Indices: 12456)
[NORMALIZE] Bounding Box: Min(-0.45, -0.98, -0.32) Max(0.45, 0.98, 0.32)
[NORMALIZE] Center: (0.0, 0.0, 0.0)
[NORMALIZE] Dimensions: 0.9 x 1.96 x 0.64
[NORMALIZE] Max dimension: 1.96
[NORMALIZE] Applying centering offset: (0.0, 0.0, 0.0)
[NORMALIZE] Applying uniform scale: 0.510
[NORMALIZE] Artifact normalized successfully
[NORMALIZE] New center: (0.0, 0.0, 0.0)
```

---

## **Press 'I' for Artifact Info**

```
========== ARTIFACT INFO ==========
Model: King1
Vertices: 4523
Triangles: 4152
Normalized Size: 1.0 units
Original Max Dimension: 3.84
Scale Factor: 0.26
===================================
```

---

## **Why This Matters**

### **Before Normalization:**
```
King1: Size 5.2 units, centered at (1.2, 0.8, -0.5)
King2: Size 0.3 units, centered at (0.0, 2.1, 0.0)

? Different zoom levels needed
? Rotation center unpredictable
? Hard to compare visually
```

### **After Normalization:**
```
King1: Size 1.0 units, centered at (0, 0, 0)
King2: Size 1.0 units, centered at (0, 0, 0)

? Same zoom works for both
? Perfect rotation around center
? Fair visual comparison
```

---

## **Technical Details**

### **Normalization Formula**
```
1. offset = -(max + min) / 2           // Center at origin
2. scale = TARGET_SIZE / max_dimension // Uniform scaling
3. vertex_new = (vertex_old + offset) * scale
```

### **Target Size**
```cpp
const float TARGET_SIZE = 1.0f;  // All artifacts fit in 1 unit cube
```

### **Bounding Box**
```cpp
boundingBoxMin: (min_x, min_y, min_z)
boundingBoxMax: (max_x, max_y, max_z)
center: (boundingBoxMin + boundingBoxMax) / 2
```

---

## **Museum Interaction Unchanged**

? Fixed camera at `(0, 0, zoom)`  
? Right-click + drag rotates artifact  
? Mouse wheel zooms camera  
? Artifact always at screen center  
? Vertical rotation clamped to ±89°  

---

## **All Original Controls Still Work**

| Key | Function |
|-----|----------|
| **1/2** | Switch models |
| **S/G** | Stone/Gold texture |
| **R** | Reset view |
| **V** | Wireframe mode |
| **SPACE** | Auto-rotation |
| **+/-** | Mouse sensitivity |
| **ESC** | Exit |

---

## **Comparison Testing**

### **Test Normalization Quality:**
```
1. Load King1 (press 1)
2. Press I - note max dimension
3. Load King2 (press 2)
4. Press I - compare statistics

Both should show:
- Center: (0, 0, 0)
- Normalized Size: 1.0 units
- Similar visual size on screen
```

### **Test Rotation Consistency:**
```
1. Right-click drag King1
2. Note how it rotates around center
3. Switch to King2 (press 2)
4. Right-click drag King2
5. Should rotate identically around center
```

---

## **For Academic Use**

### **Publication-Ready Data**
Press **I** to get normalization statistics suitable for:
- Figure captions
- Method sections
- Supplementary data

### **Reproducible Viewing**
All artifacts display consistently:
- Same center point
- Same size reference
- Same interaction behavior

### **Fair Comparison**
Compare artifacts on equal footing:
- No scale bias
- Consistent framing
- Objective visual assessment

---

## **Troubleshooting**

### **Artifact appears too small/large?**
- This is now **impossible** - all normalized to 1.0 units
- Adjust zoom with mouse wheel if needed

### **Artifact off-center?**
- This is now **impossible** - all centered at (0,0,0)
- Press R to reset camera if view shifted

### **Want original size back?**
- Check console output for "Original Max Dimension"
- Multiply normalized coords by (1.0 / scale factor)

---

## **Next Phase Preview**

?? **Coming in Priority 2:**
- **Annotation System**: Click to place markers with notes
- **Measurement Tools**: Point-to-point distance
- **Scale Bar Overlay**: Real-world size reference
- **Multiple Lighting**: Dynamic point lights

---

## **Status**

? **PRIORITY 1 COMPLETE**  
? All artifacts automatically normalized  
? Consistent behavior guaranteed  
? Ready for advanced features  

**Build Status**: ? Compiles successfully  
**Test Status**: ? All features functional  
**Documentation**: ? Complete  

