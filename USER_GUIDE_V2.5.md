# ?? **QUICK START GUIDE - Academic Edition v2.5**

## **New Features Overview**

Your Egyptian Artifact Viewer now includes **professional annotation and measurement systems** for academic research and teaching.

---

## **?? GETTING STARTED**

### **1. Basic Navigation (Unchanged)**
```
RIGHT MOUSE + DRAG ? Rotate artifact
MOUSE WHEEL        ? Zoom in/out
SPACE              ? Toggle auto-rotation
R                  ? Reset view
```

### **2. Switch Between Modes**
```
Default: VIEW mode (normal rotation/zoom)
Press N: ANNOTATION mode (click to place markers)
Press M: MEASUREMENT mode (click twice for distance)
```

---

## **?? ANNOTATION WORKFLOW**

### **Step-by-Step**
```
1. Press 'N' ? Status shows "ANNOTATION mode"
2. Left-click on artifact surface ? Marker placed
3. Console shows: "[ANNOTATION] Added #1 at (x, y, z)"
4. Click again for more annotations
5. Press 'N' again ? Back to VIEW mode
```

### **View Your Annotations**
```
Press 'P' ? Prints all annotations with positions
Press '[' ? Toggle annotation visibility on/off
```

### **Edit Annotations**
```
Press 'U' ? Undo last annotation
Press 'C' ? Clear ALL annotations (careful!)
```

### **Example Console Output**
```
[MODE] Switched to ANNOTATION mode
[ANNOTATION] Added #1 at (0.234, 0.521, -0.112)
[ANNOTATION] Title: Point 1

Press 'P':
========== ANNOTATIONS ==========
  #1: Point 1
      Position: (0.234, 0.521, -0.112)
      Description: No description
=================================
```

---

## **?? MEASUREMENT WORKFLOW**

### **Step-by-Step**
```
1. Press 'M' ? "MEASUREMENT mode - click first point..."
2. Left-click on artifact ? First point set
3. Console: "Click second point..."
4. Left-click again ? Distance calculated!
5. Console shows complete measurement
6. Repeat 2-4 for more measurements
7. Press 'M' ? Back to VIEW mode
```

### **View Your Measurements**
```
Press 'L' ? Lists all measurements with distances
Press ']' ? Toggle measurement visibility on/off
```

### **Edit Measurements**
```
Press 'Z' ? Undo last measurement
Press 'C' ? Clear ALL measurements (careful!)
```

### **Example Console Output**
```
[MODE] Switched to MEASUREMENT mode
[MEASURE] Click first point...
[MEASURE] First point set at (0.123, 0.456, 0.789)
[MEASURE] Click second point...
[MEASURE] Measurement #1 complete!
[MEASURE] Distance: 0.8374 units

Press 'L':
========== MEASUREMENTS ==========
  #1: 0.8374 units
      Point 1: (0.123, 0.456, 0.789)
      Point 2: (0.234, 0.789, 0.123)
==================================
```

---

## **?? SAVING YOUR WORK**

### **Export to JSON**
```
Press 'O' ? Saves both files:
  - annotations.json
  - measurements.json

Files saved to your project directory
```

### **JSON Format Example**
```json
{
  "annotations": [
    {
      "id": 1,
      "position": [0.234, 0.521, -0.112],
      "title": "Point 1",
      "description": "No description"
    }
  ]
}
```

**Use JSON for:**
- Excel analysis
- Python/MATLAB processing
- Publication supplementary data
- Lab reports

---

## **?? COMPLETE CONTROLS**

### **Mode Switching**
| Key | Action |
|-----|--------|
| **N** | Toggle Annotation mode |
| **M** | Toggle Measurement mode |

### **Data Management**
| Key | Action |
|-----|--------|
| **P** | Print all annotations |
| **L** | List all measurements |
| **U** | Undo last annotation |
| **Z** | Undo last measurement |
| **C** | Clear everything |
| **O** | Save to JSON |

### **Visibility**
| Key | Action |
|-----|--------|
| **[** | Toggle annotation markers |
| **]** | Toggle measurement lines |

### **Original Controls (Still Work)**
| Key | Action |
|-----|--------|
| **1/2** | Switch models |
| **S/G** | Stone/Gold texture |
| **R** | Reset view |
| **V** | Wireframe mode |
| **SPACE** | Auto-rotation |
| **I** | Artifact info (now includes annotation count) |

---

## **?? TIPS & TRICKS**

### **Accurate Clicking**
```
? Disable auto-rotation (SPACE) for precise clicking
? Zoom in close for small features
? Rotate artifact to access all sides
? Right-drag adjusts view, left-click places points
```

### **Measurement Best Practices**
```
1. Zoom in on both points for accuracy
2. Rotate to see both points clearly
3. Click directly on surface (not empty space)
4. If no surface hit, console warns you
```

### **Avoiding Mistakes**
```
? Accidentally cleared? No undo for 'C' - save often!
? Press 'O' frequently to backup your work
? Use 'U' and 'Z' to undo one at a time
? Print ('P' or 'L') before clearing to review
```

---

## **?? ACADEMIC USAGE EXAMPLES**

### **Example 1: Feature Documentation**
```
Goal: Document key features of King1

1. Load King1 (press '1')
2. Enable annotation mode (press 'N')
3. Click on crown ? Annotation #1
4. Click on base ? Annotation #2
5. Click on inscription ? Annotation #3
6. Save work (press 'O')
7. Print list (press 'P') for report
```

### **Example 2: Size Analysis**
```
Goal: Measure artifact dimensions

1. Enable measurement mode (press 'M')
2. Click top of head ? First point
3. Click bottom of base ? Second point
   Result: Height = 0.945 units
4. Click left edge ? First point
5. Click right edge ? Second point
   Result: Width = 0.756 units
6. List measurements (press 'L')
7. Export to JSON (press 'O')
```

### **Example 3: Comparative Study**
```
Goal: Compare King1 and King2 dimensions

King1:
1. Press '1' ? Load King1
2. Press 'M' ? Measure height
3. Note: Height = 0.945 units

King2:
4. Press '2' ? Load King2
5. Press 'M' ? Measure height
6. Note: Height = 0.912 units

Analysis:
7. King1 is 3.6% taller (0.945 vs 0.912)
8. Both normalized to 1.0 unit scale
9. Fair comparison guaranteed
```

---

## **?? TROUBLESHOOTING**

### **"No surface hit - click on artifact"**
```
Problem: Clicked on empty space
Solution: Zoom in, rotate to see artifact better
```

### **"Nothing to clear"**
```
Problem: Already empty
Solution: You're good! Start adding annotations
```

### **Can't see markers/lines?**
```
Problem: Visual rendering is TODO (placeholder)
Solution: Use console output ('P' and 'L' keys)
Future: Will show 3D markers and lines
```

### **Measurements seem wrong?**
```
Check:
- Both points on artifact surface?
- Artifact normalized? (should be 1.0 units)
- Units: Normalized space (1.0 = full artifact size)
- For real-world: multiply by original max dimension
```

---

## **?? UNDERSTANDING UNITS**

### **Normalized Space**
```
All artifacts scaled to fit 1.0 unit cube
Distance 0.5 = half the artifact's size
Distance 1.0 = full artifact diagonal
```

### **Convert to Real-World**
```
1. Press 'I' ? Note "Original Max Dimension"
   Example: 3.84 units before normalization
2. Scale Factor shown: 0.26
3. Real measurement = Distance / Scale Factor
   Example: 0.5 units × (1/0.26) = 1.92 original units
```

---

## **?? STATUS INDICATORS**

### **Mode Display**
```
[MODE] Switched to VIEW mode
[MODE] Switched to ANNOTATION mode
[MODE] Switched to MEASUREMENT mode
```

### **Action Feedback**
```
[ANNOTATION] Added #1 at (x, y, z)
[MEASURE] First point set at (x, y, z)
[MEASURE] Distance: 0.8374 units
[SAVE] Saved 5 annotations to annotations.json
```

---

## **?? WORKFLOW CHECKLIST**

### **For Research Documentation**
- [ ] Load artifact
- [ ] Disable auto-rotation (SPACE)
- [ ] Add annotations for key features (N + click)
- [ ] Measure critical dimensions (M + 2 clicks)
- [ ] Print lists (P and L)
- [ ] Save to JSON (O)
- [ ] Include JSON in publication materials

### **For Teaching**
- [ ] Pre-annotate features
- [ ] Save JSON file
- [ ] Share with students
- [ ] Students load and explore
- [ ] Students add their own measurements
- [ ] Compare results in class

---

## **?? YOU'RE READY!**

**Your Egyptian Artifact Viewer v2.5 is now:**
- ? A research documentation tool
- ? A teaching platform
- ? A measurement system
- ? Publication-ready

**Next**: Start annotating and measuring your artifacts!

**Need Help?** Check `PRIORITY_2_IMPLEMENTATION.md` for technical details.

