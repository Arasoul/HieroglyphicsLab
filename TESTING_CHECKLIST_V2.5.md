# ? **TESTING CHECKLIST - v2.5**

## **Priority 2 Feature Verification**

Use this checklist to verify all new features are working correctly.

---

## **?? RAY-CASTING SYSTEM**

### **Test 1: Basic Point Selection**
- [ ] Load artifact (King1)
- [ ] Press 'N' (annotation mode)
- [ ] Left-click on artifact surface
- [ ] Console shows: `[ANNOTATION] Added #1 at (x, y, z)`
- [ ] Click on empty space
- [ ] Console shows: `No surface hit - click on artifact`

**Expected**: Ray-casting detects surface hits accurately

---

### **Test 2: Rotation Independence**
- [ ] Rotate artifact with right-drag
- [ ] Press 'N' (annotation mode)
- [ ] Left-click on same surface feature
- [ ] Position should be in world space (not screen space)
- [ ] Rotate artifact again
- [ ] Annotation should stay fixed to surface

**Expected**: Points stay locked to artifact surface

---

## **?? ANNOTATION SYSTEM**

### **Test 3: Basic Annotation**
- [ ] Press 'N' ? Enter annotation mode
- [ ] Left-click 3 times on different surfaces
- [ ] Console shows 3 annotations added (#1, #2, #3)
- [ ] Press 'P' ? Print annotations
- [ ] Should see all 3 with positions

**Expected**: Multiple annotations work correctly

---

### **Test 4: Undo Annotation**
- [ ] Add 2 annotations
- [ ] Press 'U' ? Undo last
- [ ] Console: `[ANNOTATION] Removed annotation #2`
- [ ] Press 'P' ? Should only see #1
- [ ] Press 'U' again ? Removes #1
- [ ] Press 'U' again ? Nothing to undo

**Expected**: Undo removes last annotation only

---

### **Test 5: Clear All Annotations**
- [ ] Add 3 annotations
- [ ] Press 'C' ? Clear all
- [ ] Console: `All annotations cleared`
- [ ] Press 'P' ? No annotations to display
- [ ] Add new annotation ? Should be #1 again

**Expected**: Clear removes everything, IDs reset

---

### **Test 6: Annotation Visibility Toggle**
- [ ] Add annotations
- [ ] Press '[' ? Toggle visibility
- [ ] Console: `Annotations visibility: OFF`
- [ ] Press '[' again
- [ ] Console: `Annotations visibility: ON`
- [ ] (Visual markers TODO - no change yet)

**Expected**: Toggle state tracked (rendering TODO)

---

## **?? MEASUREMENT SYSTEM**

### **Test 7: Basic Measurement**
- [ ] Press 'M' ? Enter measurement mode
- [ ] Console: `Click first point...`
- [ ] Left-click on artifact
- [ ] Console: `First point set at (x, y, z)`
- [ ] Console: `Click second point...`
- [ ] Left-click another point
- [ ] Console: `Measurement #1 complete!`
- [ ] Console shows distance

**Expected**: Two-step measurement works

---

### **Test 8: Multiple Measurements**
- [ ] Press 'M' ? Measurement mode
- [ ] Complete first measurement (#1)
- [ ] Click two more points (#2)
- [ ] Click two more points (#3)
- [ ] Press 'L' ? List measurements
- [ ] Should see 3 measurements with distances

**Expected**: Multiple measurements accumulate

---

### **Test 9: Measurement Accuracy**
- [ ] Zoom in very close
- [ ] Measure between two nearby points
- [ ] Note distance (e.g., 0.123 units)
- [ ] Rotate artifact 180°
- [ ] Measure same points again
- [ ] Distance should be identical

**Expected**: Measurements consistent across rotations

---

### **Test 10: Undo Measurement**
- [ ] Add 2 measurements
- [ ] Press 'Z' ? Undo last
- [ ] Console: `[MEASURE] Removed measurement #2`
- [ ] Press 'L' ? Should only see #1

**Expected**: Undo removes last measurement

---

### **Test 11: Clear All Measurements**
- [ ] Add 3 measurements
- [ ] Press 'C' ? Clear all
- [ ] Console: `All measurements cleared`
- [ ] Press 'L' ? No measurements to display

**Expected**: Clear removes everything

---

### **Test 12: Measurement Visibility Toggle**
- [ ] Add measurements
- [ ] Press ']' ? Toggle visibility
- [ ] Console: `Measurements visibility: OFF`
- [ ] Press ']' again
- [ ] Console: `Measurements visibility: ON`

**Expected**: Toggle state tracked

---

## **?? SAVE/LOAD SYSTEM**

### **Test 13: JSON Export - Annotations**
- [ ] Add 3 annotations
- [ ] Press 'O' ? Save
- [ ] Console: `Saved 3 annotations to annotations.json`
- [ ] Open `annotations.json` in text editor
- [ ] Verify JSON structure is correct
- [ ] Check all 3 annotations present

**Expected File Content**:
```json
{
  "annotations": [
    {
      "id": 1,
      "position": [x, y, z],
      "title": "Point 1",
      "description": "No description"
    }
  ]
}
```

---

### **Test 14: JSON Export - Measurements**
- [ ] Add 2 measurements
- [ ] Press 'O' ? Save
- [ ] Console: `Saved 2 measurements to measurements.json`
- [ ] Open `measurements.json` in text editor
- [ ] Verify JSON structure
- [ ] Check distances are numbers

**Expected File Content**:
```json
{
  "measurements": [
    {
      "id": 1,
      "point1": [x, y, z],
      "point2": [x, y, z],
      "distance": 0.xxx
    }
  ]
}
```

---

### **Test 15: Save Empty Data**
- [ ] Clear all annotations and measurements
- [ ] Press 'O' ? Save
- [ ] Open JSON files
- [ ] Should see empty arrays `[]`

**Expected**: Valid JSON even when empty

---

## **?? MODE SWITCHING**

### **Test 16: Mode State Management**
- [ ] Default mode: VIEW
- [ ] Press 'N' ? ANNOTATION mode
- [ ] Console: `Switched to ANNOTATION mode`
- [ ] Press 'N' again ? VIEW mode
- [ ] Press 'M' ? MEASUREMENT mode
- [ ] Press 'M' again ? VIEW mode

**Expected**: Toggle behavior works

---

### **Test 17: Mode Exclusivity**
- [ ] Press 'N' ? ANNOTATION mode
- [ ] Press 'M' ? Should switch to MEASUREMENT
- [ ] Not both at same time

**Expected**: Only one mode active

---

### **Test 18: Mode Persistence**
- [ ] Enter MEASUREMENT mode
- [ ] Set first point
- [ ] Press 'M' ? Exit to VIEW
- [ ] First point should be discarded
- [ ] Enter MEASUREMENT mode again
- [ ] Should ask for first point (fresh start)

**Expected**: Exiting mode resets state

---

## **?? INTERACTION TESTING**

### **Test 19: Right-Click Doesn't Place Points**
- [ ] Enter ANNOTATION mode
- [ ] Right-click and drag
- [ ] Should rotate artifact, NOT place annotation
- [ ] Left-click ? Places annotation

**Expected**: Right-click reserved for rotation

---

### **Test 20: Annotation While Rotating**
- [ ] Enter ANNOTATION mode
- [ ] Start rotating (right-drag)
- [ ] While dragging, left-click
- [ ] Should NOT place annotation during drag

**Expected**: Clean separation of rotation and placement

---

### **Test 21: Zoom Doesn't Affect Measurements**
- [ ] Add measurement at zoom 3.5
- [ ] Note distance
- [ ] Zoom out to 10.0
- [ ] Add same measurement
- [ ] Distances should be identical

**Expected**: Measurements independent of zoom

---

## **?? DATA VALIDATION**

### **Test 22: Normalized Space Verification**
- [ ] Press 'I' ? Check artifact info
- [ ] Note: "Normalized Size: 1.0 units"
- [ ] Measure from one extreme to opposite
- [ ] Distance should be ? 1.732 (diagonal of unit cube)
- [ ] Measure smaller features
- [ ] Should be < 1.0

**Expected**: All measurements in normalized space

---

### **Test 23: Multiple Artifacts**
- [ ] Load King1, add annotations
- [ ] Press 'O' ? Save
- [ ] Press '2' ? Switch to King2
- [ ] Previous annotations should still exist
- [ ] Add new annotations
- [ ] Should continue from previous ID

**Expected**: Data persists across model switches

---

### **Test 24: Artifact Info Display**
- [ ] Add 3 annotations and 2 measurements
- [ ] Press 'I' ? Info
- [ ] Should show:
  - Vertices count
  - Triangles count
  - Normalization data
  - **Annotations: 3**
  - **Measurements: 2**

**Expected**: Info includes annotation/measurement counts

---

## **?? ERROR HANDLING**

### **Test 25: Click Miss Handling**
- [ ] Enter ANNOTATION mode
- [ ] Rotate so artifact is small on screen
- [ ] Click far from artifact
- [ ] Console: `No surface hit - click on artifact`
- [ ] Should NOT create annotation

**Expected**: Graceful failure message

---

### **Test 26: Empty Data Operations**
- [ ] Start fresh (no data)
- [ ] Press 'P' ? Should say "No annotations"
- [ ] Press 'L' ? Should say "No measurements"
- [ ] Press 'U' ? No effect (nothing to undo)
- [ ] Press 'Z' ? No effect

**Expected**: No crashes on empty operations

---

## **?? FINAL VERIFICATION**

### **Complete Workflow Test**
```
Scenario: Research Documentation

1. [ ] Load King1
2. [ ] Disable auto-rotation (SPACE)
3. [ ] Press 'N' ? Annotation mode
4. [ ] Click on 5 different features
5. [ ] Press 'P' ? Print annotations (verify 5)
6. [ ] Press 'M' ? Measurement mode
7. [ ] Measure 3 different distances
8. [ ] Press 'L' ? List measurements (verify 3)
9. [ ] Press 'O' ? Save to JSON
10. [ ] Verify both JSON files exist
11. [ ] Open JSON files ? Check structure
12. [ ] Switch to King2 (press '2')
13. [ ] Data should persist
14. [ ] Add more annotations/measurements
15. [ ] Press 'O' ? Save again (should append)
16. [ ] Press 'I' ? Check counts
17. [ ] Press 'C' ? Clear all
18. [ ] Verify cleared (P and L show empty)
```

**Expected**: Complete workflow executes without errors

---

## **? SUCCESS CRITERIA**

**Pass if ALL of these are true:**
- [ ] Ray-casting detects surface hits accurately
- [ ] Annotations can be placed, viewed, and saved
- [ ] Measurements calculate correct distances
- [ ] JSON files export with valid structure
- [ ] Mode switching works cleanly
- [ ] Undo operations work correctly
- [ ] Clear operations work correctly
- [ ] No crashes or errors during testing
- [ ] Console output is clear and helpful
- [ ] Data persists across model switches

---

## **?? KNOWN LIMITATIONS** (Not Failures)

These are expected (TODO for Priority 3):
- ?? No visual markers rendered (placeholder)
- ?? No measurement lines shown (placeholder)
- ?? No text overlay for distances (placeholder)
- ?? No JSON import (export only)
- ?? No annotation editing (only undo last)

**These are documented and planned for future phases.**

---

## **?? TEST RESULTS**

**Date**: _______________  
**Tester**: _______________  
**Build**: v2.5  

**Overall Status**: 
- [ ] ? All tests passed
- [ ] ?? Minor issues (list below)
- [ ] ? Critical failures (report immediately)

**Notes**:
_______________________________________
_______________________________________
_______________________________________

**Recommendation**:
- [ ] Ready for production use
- [ ] Needs fixes before use
- [ ] Ready for Priority 3 development

---

**Testing Status**: ? NOT TESTED / ? PASS / ? FAIL

