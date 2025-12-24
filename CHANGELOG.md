# Changelog

## [2.5.0] - Current Version

### Added
- Annotation system - Click to mark points on the model
- Measurement system - Click two points to get distance
- Ray-casting for accurate 3D point selection
- JSON export for annotations and measurements
- Keyboard controls for annotation/measurement modes

### Controls Added
- `N` - Toggle annotation mode
- `M` - Toggle measurement mode  
- `P` - Print annotations
- `L` - List measurements
- `U` - Undo last annotation
- `Z` - Undo last measurement
- `O` - Save to JSON
- `C` - Clear all data

## [2.0.0]

### Added
- Automatic model normalization
- Centers all models at origin
- Scales to consistent 1.0 unit size
- Detailed console output for normalization process

### Fixed
- Models now have consistent sizes
- Rotation always around center
- Zoom works same for all models

## [1.5.0]

### Added
- Texture mapping system
- Stone texture (weathered look)
- Gold texture (metallic look)
- Runtime texture switching (S/G keys)

## [1.0.0]

### Initial Release
- 3D model viewing with OpenGL
- Phong lighting
- Mouse rotation and zoom
- Auto-rotation mode
- Dual model support (King1/King2)
- OBJ file loading
- Wireframe mode

## Known Issues (All Versions)

- Annotations are stored but not visually rendered (data is correct)
- Measurements are stored but lines not drawn (data is correct)
- Check console output to see annotation/measurement data

## Planned for v3.0

- Visual rendering of annotation markers
- Line drawing for measurements
- 3D text labels
- Import JSON files
- Edit existing annotations
