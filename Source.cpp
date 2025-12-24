#include "Angel.h"
#include "OBJLoader.h"
#include "glm/glm.hpp"
#include <glm/ext.hpp>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <iostream>
#include <chrono>
#include <limits>
#include <vector>
#include <string>
#include <fstream>

typedef Angel::vec4 color4;
typedef Angel::vec4 point4;

// ============================================================================
// ANNOTATION & MEASUREMENT STRUCTURES
// ============================================================================

struct Annotation {
    glm::vec3 position;      // 3D world position
    std::string title;       // Short label
    std::string description; // Detailed note
    int id;                  // Unique identifier
    glm::vec3 color;        // Visual marker color
};

struct Measurement {
    glm::vec3 point1;
    glm::vec3 point2;
    float distance;
    int id;
    bool active;            // For two-point measurement workflow
};

std::vector<Annotation> annotations;
std::vector<Measurement> measurements;

// Annotation/Measurement state
enum InteractionMode { MODE_VIEW, MODE_ANNOTATE, MODE_MEASURE };
InteractionMode currentInteractionMode = MODE_VIEW;

Measurement activeMeasurement;  // For two-click measurement
bool measurementFirstPointSet = false;

int nextAnnotationId = 1;
int nextMeasurementId = 1;

// ============================================================================
// GEOMETRY SECTION
// ============================================================================
struct ArtifactData {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;
    glm::vec3 boundingBoxMin;
    glm::vec3 boundingBoxMax;
    glm::vec3 center;
    float maxDimension;
    glm::vec3 scale;
};

ArtifactData king1Data;
ArtifactData king2Data;
ArtifactData* currentArtifact = nullptr;
// ============================================================================

// Core rendering variables
GLuint program, vao, vbo, ibo, vPosition, vNormal, vTexture, modelUniform, viewUniform, projectionUniform,
cameraUniform;

// Texture support
GLuint stoneTexture, goldTexture;
GLuint king1Texture, king2Texture;

glm::mat4 model;

// Fixed camera variables (museum-style)
glm::vec3 cameraPos;
glm::mat4 view, projection;

// Model selection
int currentModel = 1; // 1 = king1, 2 = king2

// Artifact rotation variables (user-controlled)
float artifactRotationX = 0.0f;
float artifactRotationY = 0.0f;

// Auto-rotation
float autoRotationAngle = 0.0f;
bool autoRotate = true;

// Mouse interaction
bool rightMousePressed = false;
int lastMouseX = 512, lastMouseY = 512;
bool firstMouseDrag = true;
float mouseSensitivity = 0.5f;

// Zoom variables
float zoomLevel = 3.5f;
float minZoom = 0.5f;
float maxZoom = 15.0f;

// Rendering mode
bool wireframeMode = false;
bool showAxes = false;
bool showBoundingBox = false;
bool showAnnotations = true;
bool showMeasurements = true;

// Normalization settings
const float TARGET_SIZE = 1.0f;

// Delta time calculation
std::chrono::high_resolution_clock::time_point lastFrameTime;
float deltaTime = 0.0f;

// ============================================================================
// RAY-CASTING FOR 3D POINT SELECTION
// ============================================================================

bool rayTriangleIntersect(
    const glm::vec3& rayOrigin, 
    const glm::vec3& rayDir,
    const glm::vec3& v0, 
    const glm::vec3& v1, 
    const glm::vec3& v2,
    float& t)
{
    const float EPSILON = 0.0000001f;
    glm::vec3 edge1 = v1 - v0;
    glm::vec3 edge2 = v2 - v0;
    glm::vec3 h = glm::cross(rayDir, edge2);
    float a = glm::dot(edge1, h);
    
    if (a > -EPSILON && a < EPSILON)
        return false;
    
    float f = 1.0f / a;
    glm::vec3 s = rayOrigin - v0;
    float u = f * glm::dot(s, h);
    
    if (u < 0.0f || u > 1.0f)
        return false;
    
    glm::vec3 q = glm::cross(s, edge1);
    float v = f * glm::dot(rayDir, q);
    
    if (v < 0.0f || u + v > 1.0f)
        return false;
    
    t = f * glm::dot(edge2, q);
    
    if (t > EPSILON)
        return true;
    
    return false;
}

bool pick3DPoint(int mouseX, int mouseY, glm::vec3& outPoint)
{
    if (!currentArtifact || currentArtifact->indices.empty())
        return false;
    
    // Convert mouse coords to NDC
    float x = (2.0f * mouseX) / 1024.0f - 1.0f;
    float y = 1.0f - (2.0f * mouseY) / 1024.0f;
    
    // Create ray in clip space
    glm::vec4 rayClip(x, y, -1.0f, 1.0f);
    
    // To eye space
    glm::vec4 rayEye = glm::inverse(projection) * rayClip;
    rayEye = glm::vec4(rayEye.x, rayEye.y, -1.0f, 0.0f);
    
    // To world space
    glm::vec3 rayWorld = glm::vec3(glm::inverse(view) * rayEye);
    rayWorld = glm::normalize(rayWorld);
    
    glm::vec3 rayOrigin = cameraPos;
    
    // Apply inverse model transform to ray
    glm::mat4 invModel = glm::inverse(model);
    glm::vec3 localRayOrigin = glm::vec3(invModel * glm::vec4(rayOrigin, 1.0f));
    glm::vec3 localRayDir = glm::normalize(glm::vec3(invModel * glm::vec4(rayWorld, 0.0f)));
    
    // Test against all triangles
    float closestT = std::numeric_limits<float>::max();
    bool hit = false;
    
    for (size_t i = 0; i < currentArtifact->indices.size(); i += 3) {
        const Vertex& v0 = currentArtifact->vertices[currentArtifact->indices[i]]
;
        const Vertex& v1 = currentArtifact->vertices[currentArtifact->indices[i + 1]];
        const Vertex& v2 = currentArtifact->vertices[currentArtifact->indices[i + 2]];
        
        float t;
        if (rayTriangleIntersect(localRayOrigin, localRayDir, v0.position, v1.position, v2.position, t)) {
            if (t < closestT) {
                closestT = t;
                hit = true;
            }
        }
    }
    
    if (hit) {
        glm::vec3 localHitPoint = localRayOrigin + localRayDir * closestT;
        outPoint = glm::vec3(model * glm::vec4(localHitPoint, 1.0f));
        return true;
    }
    
    return false;
}

// ============================================================================
// ANNOTATION SYSTEM
// ============================================================================

void addAnnotation(const glm::vec3& position, const std::string& title = "", const std::string& description = "")
{
    Annotation ann;
    ann.position = position;
    ann.title = title.empty() ? ("Point " + std::to_string(nextAnnotationId)) : title;
    ann.description = description.empty() ? "No description" : description;
    ann.id = nextAnnotationId++;
    ann.color = glm::vec3(1.0f, 0.8f, 0.0f); // Gold marker
    
    annotations.push_back(ann);
    
    std::cout << "[ANNOTATION] Added #" << ann.id << " at (" 
              << position.x << ", " << position.y << ", " << position.z << ")" << std::endl;
    std::cout << "[ANNOTATION] Title: " << ann.title << std::endl;
}

void removeLastAnnotation()
{
    if (!annotations.empty()) {
        int id = annotations.back().id;
        annotations.pop_back();
        std::cout << "[ANNOTATION] Removed annotation #" << id << std::endl;
    }
}

void clearAllAnnotations()
{
    annotations.clear();
    nextAnnotationId = 1;
    std::cout << "[ANNOTATION] All annotations cleared" << std::endl;
}

// ============================================================================
// MEASUREMENT SYSTEM
// ============================================================================

void startMeasurement()
{
    activeMeasurement = Measurement();
    activeMeasurement.active = true;
    activeMeasurement.id = nextMeasurementId;
    measurementFirstPointSet = false;
    std::cout << "[MEASURE] Click first point..." << std::endl;
}

void setMeasurementPoint(const glm::vec3& point)
{
    if (!measurementFirstPointSet) {
        activeMeasurement.point1 = point;
        measurementFirstPointSet = true;
        std::cout << "[MEASURE] First point set at (" 
                  << point.x << ", " << point.y << ", " << point.z << ")" << std::endl;
        std::cout << "[MEASURE] Click second point..." << std::endl;
    }
    else {
        activeMeasurement.point2 = point;
        activeMeasurement.distance = glm::length(activeMeasurement.point2 - activeMeasurement.point1);
        activeMeasurement.active = false;
        
        measurements.push_back(activeMeasurement);
        
        std::cout << "[MEASURE] Measurement #" << activeMeasurement.id << " complete!" << std::endl;
        std::cout << "[MEASURE] Distance: " << activeMeasurement.distance << " units" << std::endl;
        std::cout << "[MEASURE] Point 1: (" << activeMeasurement.point1.x << ", " 
                  << activeMeasurement.point1.y << ", " << activeMeasurement.point1.z << ")" << std::endl;
        std::cout << "[MEASURE] Point 2: (" << activeMeasurement.point2.x << ", " 
                  << activeMeasurement.point2.y << ", " << activeMeasurement.point2.z << ")" << std::endl;
        
        nextMeasurementId++;
        measurementFirstPointSet = false;
    }
}

void removeLastMeasurement()
{
    if (!measurements.empty()) {
        int id = measurements.back().id;
        measurements.pop_back();
        std::cout << "[MEASURE] Removed measurement #" << id << std::endl;
    }
}

void clearAllMeasurements()
{
    measurements.clear();
    nextMeasurementId = 1;
    measurementFirstPointSet = false;
    std::cout << "[MEASURE] All measurements cleared" << std::endl;
}

// ============================================================================
// SAVE/LOAD SYSTEM (JSON-like text format)
// ============================================================================

void saveAnnotations(const std::string& filename)
{
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "[ERROR] Could not save annotations to " << filename << std::endl;
        return;
    }
    
    file << "{\n";
    file << "  \"annotations\": [\n";
    
    for (size_t i = 0; i < annotations.size(); ++i) {
        const auto& ann = annotations[i];
        file << "    {\n";
        file << "      \"id\": " << ann.id << ",\n";
        file << "      \"position\": [" << ann.position.x << ", " << ann.position.y << ", " << ann.position.z << "],\n";
        file << "      \"title\": \"" << ann.title << "\",\n";
        file << "      \"description\": \"" << ann.description << "\"\n";
        file << "    }" << (i < annotations.size() - 1 ? "," : "") << "\n";
    }
    
    file << "  ]\n";
    file << "}\n";
    
    file.close();
    std::cout << "[SAVE] Saved " << annotations.size() << " annotations to " << filename << std::endl;
}

void saveMeasurements(const std::string& filename)
{
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "[ERROR] Could not save measurements to " << filename << std::endl;
        return;
    }
    
    file << "{\n";
    file << "  \"measurements\": [\n";
    
    for (size_t i = 0; i < measurements.size(); ++i) {
        const auto& m = measurements[i];
        file << "    {\n";
        file << "      \"id\": " << m.id << ",\n";
        file << "      \"point1\": [" << m.point1.x << ", " << m.point1.y << ", " << m.point1.z << "],\n";
        file << "      \"point2\": [" << m.point2.x << ", " << m.point2.y << ", " << m.point2.z << "],\n";
        file << "      \"distance\": " << m.distance << "\n";
        file << "    }" << (i < measurements.size() - 1 ? "," : "") << "\n";
    }
    
    file << "  ]\n";
    file << "}\n";
    
    file.close();
    std::cout << "[SAVE] Saved " << measurements.size() << " measurements to " << filename << std::endl;
}

// ============================================================================
// RENDERING OVERLAYS (SIMPLE 2D/3D MARKERS)
// ============================================================================

void renderAnnotations()
{
    if (!showAnnotations || annotations.empty()) return;
    
    // TODO: Render spheres or billboards at annotation positions
    // For now, just a placeholder - would need simple shape rendering
    // Can use point sprites, instanced spheres, or billboards
}

void renderMeasurements()
{
    if (!showMeasurements || measurements.empty()) return;
    
    // TODO: Render lines between measurement points
    // Display distance text at midpoint
    // For now, placeholder - needs line rendering
}

void renderActiveMeasurement()
{
    if (measurementFirstPointSet && activeMeasurement.active) {
        // TODO: Render first point marker and preview line to cursor
    }
}

// ============================================================================
// GEOMETRY SECTION
// ============================================================================
void computeBoundingBox(ArtifactData& artifact)
{
    if (artifact.vertices.empty()) return;

    artifact.boundingBoxMin = glm::vec3(std::numeric_limits<float>::max());
    artifact.boundingBoxMax = glm::vec3(std::numeric_limits<float>::lowest());

    for (const auto& vertex : artifact.vertices) {
        artifact.boundingBoxMin = glm::min(artifact.boundingBoxMin, vertex.position);
        artifact.boundingBoxMax = glm::max(artifact.boundingBoxMax, vertex.position);
    }

    artifact.center = (artifact.boundingBoxMin + artifact.boundingBoxMax) * 0.5f;
    
    glm::vec3 dimensions = artifact.boundingBoxMax - artifact.boundingBoxMin;
    artifact.maxDimension = glm::max(dimensions.x, glm::max(dimensions.y, dimensions.z));

    std::cout << "[NORMALIZE] Bounding Box: Min(" << artifact.boundingBoxMin.x << ", " 
              << artifact.boundingBoxMin.y << ", " << artifact.boundingBoxMin.z << ") Max("
              << artifact.boundingBoxMax.x << ", " << artifact.boundingBoxMax.y << ", " 
              << artifact.boundingBoxMax.z << ")" << std::endl;
    std::cout << "[NORMALIZE] Center: (" << artifact.center.x << ", " 
              << artifact.center.y << ", " << artifact.center.z << ")" << std::endl;
    std::cout << "[NORMALIZE] Dimensions: " << dimensions.x << " x " 
              << dimensions.y << " x " << dimensions.z << std::endl;
    std::cout << "[NORMALIZE] Max dimension: " << artifact.maxDimension << std::endl;
}

void normalizeArtifact(ArtifactData& artifact)
{
    if (artifact.vertices.empty()) return;

    computeBoundingBox(artifact);

    // Calculate centering offset
    glm::vec3 offset = -artifact.center;

    // Calculate uniform scale to fit target size
    float uniformScale = (artifact.maxDimension > 0.0f) ? (TARGET_SIZE / artifact.maxDimension) : 1.0f;
    artifact.scale = glm::vec3(uniformScale);

    std::cout << "[NORMALIZE] Applying centering offset: (" << offset.x << ", " 
              << offset.y << ", " << offset.z << ")" << std::endl;
    std::cout << "[NORMALIZE] Applying uniform scale: " << uniformScale << std::endl;

    // Apply transformations to all vertices
    for (auto& vertex : artifact.vertices) {
        // Center at origin
        vertex.position += offset;
        // Scale uniformly
        vertex.position *= uniformScale;
    }

    // Recompute bounding box after normalization
    computeBoundingBox(artifact);

    std::cout << "[NORMALIZE] Artifact normalized successfully" << std::endl;
    std::cout << "[NORMALIZE] New center: (" << artifact.center.x << ", " 
              << artifact.center.y << ", " << artifact.center.z << ")" << std::endl;
}

// ============================================================================

void checkOpenGLError(const char* location)
{
    GLenum err;
    while ((err = glGetError()) != GL_NO_ERROR) {
        std::cerr << "[ERROR] OpenGL error at " << location << ": " << err << std::endl;
    }
}

void switchModel(int modelNum)
{
    if (modelNum == 1 && !king1Data.vertices.empty()) {
        currentModel = 1;
        currentArtifact = &king1Data;
        
        glBindVertexArray(vao);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, king1Data.vertices.size() * sizeof(Vertex), king1Data.vertices.data(), GL_STATIC_DRAW);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, king1Data.indices.size() * sizeof(unsigned int), king1Data.indices.data(), GL_STATIC_DRAW);
        glBindVertexArray(0);
        
        std::cout << "[INFO] Switched to King1 model (normalized)" << std::endl;
    }
    else if (modelNum == 2 && !king2Data.vertices.empty()) {
        currentModel = 2;
        currentArtifact = &king2Data;
        
        glBindVertexArray(vao);
        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, king2Data.vertices.size() * sizeof(Vertex), king2Data.vertices.data(), GL_STATIC_DRAW);
        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, king2Data.indices.size() * sizeof(unsigned int), king2Data.indices.data(), GL_STATIC_DRAW);
        glBindVertexArray(0);
        
        std::cout << "[INFO] Switched to King2 model (normalized)" << std::endl;
    }
}

void resetView()
{
    artifactRotationX = 0.0f;
    artifactRotationY = 0.0f;
    autoRotationAngle = 0.0f;
    zoomLevel = 3.5f;
    cameraPos = glm::vec3(0.0f, 0.0f, zoomLevel);
    std::cout << "[INFO] View reset to default" << std::endl;
}

void initLight()
{
    // Main directional light (sunlight from above-front)
    point4 light_direction(0.3f, -0.5f, -0.7f, 0.0f);

    color4 light_ambient(0.3f, 0.3f, 0.3f, 1.0f);
    color4 light_diffuse(0.8f, 0.8f, 0.8f, 1.0f);
    color4 light_specular(1.0f, 1.0f, 1.0f, 1.0f);

    // Material properties - adjusted for artifact appearance
    float material_shininess = 64.0f;
    color4 material_ambient(0.3f, 0.3f, 0.3f, 1.0f);
    color4 material_diffuse(0.8f, 0.8f, 0.8f, 1.0f);
    color4 material_specular(0.5f, 0.5f, 0.5f, 1.0f);

    glUniform4fv(glGetUniformLocation(program, "directionalLight.ambient"), 1, light_ambient);
    glUniform4fv(glGetUniformLocation(program, "directionalLight.diffuse"), 1, light_diffuse);
    glUniform4fv(glGetUniformLocation(program, "directionalLight.specular"), 1, light_specular);
    glUniform4fv(glGetUniformLocation(program, "directionalLight.direction"), 1, light_direction);

    glUniform4fv(glGetUniformLocation(program, "material.ambient"), 1, material_ambient);
    glUniform4fv(glGetUniformLocation(program, "material.diffuse"), 1, material_diffuse);
    glUniform4fv(glGetUniformLocation(program, "material.specular"), 1, material_specular);
    glUniform1f(glGetUniformLocation(program, "material.shininess"), material_shininess);

    checkOpenGLError("initLight");
}

GLuint loadTexture(const char* path)
{
    GLuint textureID;
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width, height, channels;
    unsigned char* data = stbi_load(path, &width, &height, &channels, 0);

    if (data)
    {
        GLenum format = (channels == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        std::cout << "[INFO] Texture loaded successfully: " << path << " (" << width << "x" << height << ", " << channels << " channels)" << std::endl;
        stbi_image_free(data);
    }
    else
    {
        std::cerr << "[ERROR] Failed to load texture: " << path << std::endl;
        std::cerr << "[ERROR] STB Error: " << stbi_failure_reason() << std::endl;
        std::cerr << "[ERROR] Creating fallback white texture" << std::endl;

        unsigned char whitePixel[3] = { 255, 255, 255 };
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 1, 1, 0, GL_RGB, GL_UNSIGNED_BYTE, whitePixel);
        glGenerateMipmap(GL_TEXTURE_2D);
    }

    checkOpenGLError("loadTexture");
    return textureID;
}

void initTexture()
{
    stbi_set_flip_vertically_on_load(true);

    stoneTexture = loadTexture("assets/textures/stone.jpg");
    goldTexture = loadTexture("assets/textures/gold.jpg");

    // Default texture assignments
    king1Texture = stoneTexture;
    king2Texture = goldTexture;

    std::cout << "[INFO] Textures initialized" << std::endl;
    std::cout << "[INFO] King1 default: Stone | King2 default: Gold" << std::endl;
}

void initGeometry()
{
    std::cout << "[INFO] Initializing geometry with automatic normalization..." << std::endl;

    // Load King1
    if (OBJLoader::loadOBJ("assets/models/king1.obj", king1Data.vertices, king1Data.indices)) {
        std::cout << "[INFO] King1 loaded (Vertices: " << king1Data.vertices.size() 
                  << ", Indices: " << king1Data.indices.size() << ")" << std::endl;
        normalizeArtifact(king1Data);
    }
    else {
        std::cerr << "[ERROR] Failed to load king1.obj" << std::endl;
    }

    // Load King2
    if (OBJLoader::loadOBJ("assets/models/king2.obj", king2Data.vertices, king2Data.indices)) {
        std::cout << "[INFO] King2 loaded (Vertices: " << king2Data.vertices.size() 
                  << ", Indices: " << king2Data.indices.size() << ")" << std::endl;
        normalizeArtifact(king2Data);
    }
    else {
        std::cerr << "[WARNING] Failed to load king2.obj (will use king1 only)" << std::endl;
    }

    // Set default to king1
    currentArtifact = &king1Data;

    // Create VAO/VBO/IBO
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    checkOpenGLError("VAO creation");

    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, king1Data.vertices.size() * sizeof(Vertex), king1Data.vertices.data(), GL_STATIC_DRAW);
    checkOpenGLError("VBO creation");

    glGenBuffers(1, &ibo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ibo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, king1Data.indices.size() * sizeof(unsigned int), king1Data.indices.data(), GL_STATIC_DRAW);
    checkOpenGLError("IBO creation");

    glVertexAttribPointer(vPosition, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
    glEnableVertexAttribArray(vPosition);

    glVertexAttribPointer(vNormal, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
    glEnableVertexAttribArray(vNormal);

    glVertexAttribPointer(vTexture, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texCoord));
    glEnableVertexAttribArray(vTexture);

    checkOpenGLError("Vertex attribute setup");

    glBindVertexArray(0);

    std::cout << "[INFO] Geometry initialization complete (all artifacts normalized)" << std::endl;
}

void renderReferenceAxes()
{
    if (!showAxes) return;

    // TODO: Implement simple axis lines (X=red, Y=green, Z=blue)
    // This would require a separate simple shader or immediate mode fallback
    // For now, just a placeholder for the toggle functionality
}

void renderBoundingBox()
{
    if (!showBoundingBox || !currentArtifact) return;

    // TODO: Implement bounding box wireframe rendering
    // Would render 12 edges of the box using the bounding box data
}

void init()
{
    std::cout << "[INFO] Starting initialization..." << std::endl;

    program = InitShader("vshader.glsl", "fshader.glsl");
    if (program == 0) {
        std::cerr << "[FATAL] Shader compilation failed!" << std::endl;
        exit(EXIT_FAILURE);
    }

    glUseProgram(program);

    glUniform1i(glGetUniformLocation(program, "tex"), 0);
    checkOpenGLError("Texture unit binding");

    vPosition = glGetAttribLocation(program, "vertexPosition");
    vNormal = glGetAttribLocation(program, "vertexNormal");
    vTexture = glGetAttribLocation(program, "vertexTexture");

    if (vPosition == -1 || vNormal == -1 || vTexture == -1) {
        std::cerr << "[ERROR] Failed to get attribute locations!" << std::endl;
    }

    modelUniform = glGetUniformLocation(program, "model");
    viewUniform = glGetUniformLocation(program, "view");
    projectionUniform = glGetUniformLocation(program, "projection");
    cameraUniform = glGetUniformLocation(program, "camera");

    initGeometry();

    // Fixed camera setup - centered at origin height, looking at origin
    cameraPos = glm::vec3(0.0f, 0.0f, zoomLevel);
    view = glm::lookAt(cameraPos, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));

    projection = glm::perspective(glm::radians(45.0f), 1024.0f / 1024.0f, 0.1f, 1000.0f);
    glUniformMatrix4fv(projectionUniform, 1, GL_FALSE, glm::value_ptr(projection));

    initLight();
    initTexture();

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);

    lastFrameTime = std::chrono::high_resolution_clock::now();

    std::cout << "[INFO] Initialization complete!" << std::endl;
}

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (wireframeMode) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    }
    else {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    }

    // Fixed camera - always looking at origin
    view = glm::lookAt(cameraPos, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    glUniformMatrix4fv(viewUniform, 1, GL_FALSE, glm::value_ptr(view));
    glUniform3fv(cameraUniform, 1, glm::value_ptr(cameraPos));

    glBindVertexArray(vao);

    glActiveTexture(GL_TEXTURE0);
    
    // Bind appropriate texture based on current model
    if (currentModel == 1) {
        glBindTexture(GL_TEXTURE_2D, king1Texture);
    }
    else {
        glBindTexture(GL_TEXTURE_2D, king2Texture);
    }

    // Model transformation - artifact rotates, not camera
    model = glm::mat4(1.0f);
    
    // Apply auto-rotation first (base rotation)
    if (autoRotate) {
        model = glm::rotate(model, glm::radians(autoRotationAngle), glm::vec3(0.0f, 1.0f, 0.0f));
    }
    
    // Apply user rotation on top
    model = glm::rotate(model, glm::radians(artifactRotationY), glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, glm::radians(artifactRotationX), glm::vec3(1.0f, 0.0f, 0.0f));

    glUniformMatrix4fv(modelUniform, 1, GL_FALSE, glm::value_ptr(model));

    if (currentArtifact) {
        glDrawElements(GL_TRIANGLES, static_cast<GLsizei>(currentArtifact->indices.size()), GL_UNSIGNED_INT, 0);
    }

    // Render optional overlays
    renderReferenceAxes();
    renderBoundingBox();
    renderAnnotations();
    renderMeasurements();
    renderActiveMeasurement();

    glutSwapBuffers();
}

void idle() {
    auto currentFrameTime = std::chrono::high_resolution_clock::now();
    deltaTime = std::chrono::duration<float>(currentFrameTime - lastFrameTime).count();
    lastFrameTime = currentFrameTime;

    if (deltaTime > 0.1f) deltaTime = 0.1f;

    // Auto-rotation
    if (autoRotate) {
        autoRotationAngle += 30.0f * deltaTime;
        if (autoRotationAngle >= 360.0f) {
            autoRotationAngle -= 360.0f;
        }
    }

    glutPostRedisplay();
}

void mouseButton(int button, int state, int x, int y)
{
    if (button == GLUT_RIGHT_BUTTON) {
        if (state == GLUT_DOWN) {
            rightMousePressed = true;
            firstMouseDrag = true;
            lastMouseX = x;
            lastMouseY = y;
        }
        else if (state == GLUT_UP) {
            rightMousePressed = false;
        }
    }
    
    // LEFT CLICK - Annotation/Measurement placement
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        glm::vec3 hitPoint;
        
        if (pick3DPoint(x, y, hitPoint)) {
            if (currentInteractionMode == MODE_ANNOTATE) {
                addAnnotation(hitPoint);
            }
            else if (currentInteractionMode == MODE_MEASURE) {
                setMeasurementPoint(hitPoint);
            }
        }
        else {
            if (currentInteractionMode == MODE_ANNOTATE) {
                std::cout << "[ANNOTATION] No surface hit - click on artifact" << std::endl;
            }
            else if (currentInteractionMode == MODE_MEASURE) {
                std::cout << "[MEASURE] No surface hit - click on artifact" << std::endl;
            }
        }
    }
}

void mouseWheel(int button, int dir, int x, int y)
{
    (void)button;
    (void)x;
    (void)y;

    if (dir > 0) {
        zoomLevel -= 0.3f;
        if (zoomLevel < minZoom) zoomLevel = minZoom;
    }
    else {
        zoomLevel += 0.3f;
        if (zoomLevel > maxZoom) zoomLevel = maxZoom;
    }
    
    cameraPos.z = zoomLevel;
    std::cout << "[INFO] Zoom level: " << zoomLevel << std::endl;
}

void mouseMotion(int x, int y)
{
    if (rightMousePressed) {
        if (firstMouseDrag) {
            lastMouseX = x;
            lastMouseY = y;
            firstMouseDrag = false;
            return;
        }

        float xOffset = static_cast<float>(x - lastMouseX) * mouseSensitivity;
        float yOffset = static_cast<float>(y - lastMouseY) * mouseSensitivity;

        lastMouseX = x;
        lastMouseY = y;

        // Rotate artifact around Y-axis (horizontal mouse movement)
        artifactRotationY += xOffset;

        // Rotate artifact around X-axis (vertical mouse movement) with clamping
        artifactRotationX += yOffset;
        if (artifactRotationX > 89.0f) artifactRotationX = 89.0f;
        if (artifactRotationX < -89.0f) artifactRotationX = -89.0f;

        // Wrap Y rotation
        if (artifactRotationY >= 360.0f) artifactRotationY -= 360.0f;
        if (artifactRotationY < 0.0f) artifactRotationY += 360.0f;
    }
}

void keyDown(unsigned char key, int x, int y)
{
    (void)x;
    (void)y;

    switch (key) {
    case 033:  // ESC
        glDeleteVertexArrays(1, &vao);
        glDeleteBuffers(1, &vbo);
        glDeleteBuffers(1, &ibo);
        glDeleteTextures(1, &stoneTexture);
        glDeleteTextures(1, &goldTexture);
        exit(EXIT_SUCCESS);
        break;
        
    // Model selection
    case '1':
        switchModel(1);
        break;
    case '2':
        switchModel(2);
        break;
        
    // Texture selection
    case 's':
    case 'S':
        if (currentModel == 1) {
            king1Texture = stoneTexture;
            std::cout << "[INFO] King1 texture: Stone" << std::endl;
        }
        else {
            king2Texture = stoneTexture;
            std::cout << "[INFO] King2 texture: Stone" << std::endl;
        }
        break;
    case 'g':
    case 'G':
        if (currentModel == 1) {
            king1Texture = goldTexture;
            std::cout << "[INFO] King1 texture: Gold" << std::endl;
        }
        else {
            king2Texture = goldTexture;
            std::cout << "[INFO] King2 texture: Gold" << std::endl;
        }
        break;
        
    case ' ':
        autoRotate = !autoRotate;
        std::cout << "[INFO] Auto-rotation " << (autoRotate ? "enabled" : "disabled") << std::endl;
        break;
    case 'r':
    case 'R':
        resetView();
        break;
    case 'v':
    case 'V':
        wireframeMode = !wireframeMode;
        std::cout << "[INFO] Wireframe mode " << (wireframeMode ? "enabled" : "disabled") << std::endl;
        break;
        
    // Reference visualization toggles
    case 'a':
    case 'A':
        showAxes = !showAxes;
        std::cout << "[INFO] Reference axes " << (showAxes ? "enabled" : "disabled") << std::endl;
        break;
    case 'b':
    case 'B':
        showBoundingBox = !showBoundingBox;
        std::cout << "[INFO] Bounding box " << (showBoundingBox ? "enabled" : "disabled") << std::endl;
        break;
        
    case '+':
    case '=':
        mouseSensitivity += 0.1f;
        if (mouseSensitivity > 2.0f) mouseSensitivity = 2.0f;
        std::cout << "[INFO] Mouse sensitivity: " << mouseSensitivity << std::endl;
        break;
    case '-':
    case '_':
        mouseSensitivity -= 0.1f;
        if (mouseSensitivity < 0.1f) mouseSensitivity = 0.1f;
        std::cout << "[INFO] Mouse sensitivity: " << mouseSensitivity << std::endl;
        break;
        
    // Artifact info
    case 'i':
    case 'I':
        if (currentArtifact) {
            std::cout << "\n========== ARTIFACT INFO ==========" << std::endl;
            std::cout << "Model: King" << currentModel << std::endl;
            std::cout << "Vertices: " << currentArtifact->vertices.size() << std::endl;
            std::cout << "Triangles: " << currentArtifact->indices.size() / 3 << std::endl;
            std::cout << "Normalized Size: " << TARGET_SIZE << " units" << std::endl;
            std::cout << "Original Max Dimension: " << currentArtifact->maxDimension / currentArtifact->scale.x << std::endl;
            std::cout << "Scale Factor: " << currentArtifact->scale.x << std::endl;
            std::cout << "Annotations: " << annotations.size() << std::endl;
            std::cout << "Measurements: " << measurements.size() << std::endl;
            std::cout << "===================================\n" << std::endl;
        }
        break;
        
    // ============ NEW: ANNOTATION & MEASUREMENT CONTROLS ============
    
    // Mode switching
    case 'n':
    case 'N':  // aNnotation mode
        if (currentInteractionMode == MODE_ANNOTATE) {
            currentInteractionMode = MODE_VIEW;
            std::cout << "[MODE] Switched to VIEW mode" << std::endl;
        }
        else {
            currentInteractionMode = MODE_ANNOTATE;
            std::cout << "[MODE] Switched to ANNOTATION mode - left-click to place markers" << std::endl;
        }
        break;
        
    case 'm':
    case 'M':  // Measurement mode
        if (currentInteractionMode == MODE_MEASURE) {
            currentInteractionMode = MODE_VIEW;
            measurementFirstPointSet = false;
            std::cout << "[MODE] Switched to VIEW mode" << std::endl;
        }
        else {
            currentInteractionMode = MODE_MEASURE;
            startMeasurement();
        }
        break;
        
    // Annotation controls
    case 'p':
    case 'P':  // Print annotations
        if (annotations.empty()) {
            std::cout << "[ANNOTATION] No annotations to display" << std::endl;
        }
        else {
            std::cout << "\n========== ANNOTATIONS ==========" << std::endl;
            for (const auto& ann : annotations) {
                std::cout << "  #" << ann.id << ": " << ann.title << std::endl;
                std::cout << "      Position: (" << ann.position.x << ", " 
                          << ann.position.y << ", " << ann.position.z << ")" << std::endl;
                std::cout << "      Description: " << ann.description << std::endl;
            }
            std::cout << "=================================\n" << std::endl;
        }
        break;
        
    case 'u':
    case 'U':  // Undo last annotation
        removeLastAnnotation();
        break;
        
    case 'c':
    case 'C':  // Clear annotations
        if (annotations.empty() && measurements.empty()) {
            std::cout << "[INFO] Nothing to clear" << std::endl;
        }
        else {
            clearAllAnnotations();
            clearAllMeasurements();
        }
        break;
        
    // Measurement controls
    case 'l':
    case 'L':  // List measurements
        if (measurements.empty()) {
            std::cout << "[MEASURE] No measurements to display" << std::endl;
        }
        else {
            std::cout << "\n========== MEASUREMENTS ==========" << std::endl;
            for (const auto& m : measurements) {
                std::cout << "  #" << m.id << ": " << m.distance << " units" << std::endl;
                std::cout << "      Point 1: (" << m.point1.x << ", " 
                          << m.point1.y << ", " << m.point1.z << ")" << std::endl;
                std::cout << "      Point 2: (" << m.point2.x << ", " 
                          << m.point2.y << ", " << m.point2.z << ")" << std::endl;
            }
            std::cout << "==================================\n" << std::endl;
        }
        break;
        
    case 'z':
    case 'Z':  // Undo last measurement
        removeLastMeasurement();
        break;
        
    // Save/Load
    case 'o':
    case 'O':  // Output/save
        saveAnnotations("annotations.json");
        saveMeasurements("measurements.json");
        std::cout << "[SAVE] Data saved to annotations.json and measurements.json" << std::endl;
        break;
        
    // Toggle visibility
    case '[':
        showAnnotations = !showAnnotations;
        std::cout << "[INFO] Annotations visibility: " << (showAnnotations ? "ON" : "OFF") << std::endl;
        break;
        
    case ']':
        showMeasurements = !showMeasurements;
        std::cout << "[INFO] Measurements visibility: " << (showMeasurements ? "ON" : "OFF") << std::endl;
        break;
    }
}

int main(int argc, char** argv)
{
    std::cout << "===========================================================" << std::endl;
    std::cout << "  Egyptian Artifact Viewer - Academic Edition v2.5" << std::endl;
    std::cout << "  Now with Annotation & Measurement Systems" << std::endl;
    std::cout << "===========================================================" << std::endl;
    std::cout << "Mouse Controls:" << std::endl;
    std::cout << "  RIGHT MOUSE + DRAG - Rotate artifact" << std::endl;
    std::cout << "  LEFT MOUSE CLICK   - Place annotation/measurement point" << std::endl;
    std::cout << "  MOUSE WHEEL        - Zoom in/out" << std::endl;
    std::cout << "-----------------------------------------------------------" << std::endl;
    std::cout << "Basic Controls:" << std::endl;
    std::cout << "  1/2   - Switch between King1/King2 models" << std::endl;
    std::cout << "  S/G   - Apply Stone/Gold texture" << std::endl;
    std::cout << "  R     - Reset view" << std::endl;
    std::cout << "  V     - Toggle wireframe" << std::endl;
    std::cout << "  SPACE - Toggle auto-rotation" << std::endl;
    std::cout << "  I     - Display artifact information" << std::endl;
    std::cout << "-----------------------------------------------------------" << std::endl;
    std::cout << "NEW: Annotation & Measurement Controls:" << std::endl;
    std::cout << "  N     - Toggle ANNOTATION mode (left-click to place)" << std::endl;
    std::cout << "  M     - Toggle MEASUREMENT mode (2 clicks for distance)" << std::endl;
    std::cout << "  P     - Print all annotations" << std::endl;
    std::cout << "  L     - List all measurements" << std::endl;
    std::cout << "  U     - Undo last annotation" << std::endl;
    std::cout << "  Z     - Undo last measurement" << std::endl;
    std::cout << "  C     - Clear all annotations & measurements" << std::endl;
    std::cout << "  O     - Output/save to JSON files" << std::endl;
    std::cout << "  [     - Toggle annotation visibility" << std::endl;
    std::cout << "  ]     - Toggle measurement visibility" << std::endl;
    std::cout << "  ESC   - Exit" << std::endl;
    std::cout << "===========================================================" << std::endl;
    std::cout << "FEATURES:" << std::endl;
    std::cout << "  ? Ray-casting for precise 3D point selection" << std::endl;
    std::cout << "  ? Annotation system with markers and descriptions" << std::endl;
    std::cout << "  ? Point-to-point distance measurement" << std::endl;
    std::cout << "  ? Save/load annotations & measurements (JSON)" << std::endl;
    std::cout << "  ? Automatic artifact normalization" << std::endl;
    std::cout << "  ? Museum-grade interaction (fixed camera)" << std::endl;
    std::cout << "===========================================================" << std::endl;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH);
    glutInitWindowSize(1024, 1024);
    glutInitContextVersion(3, 2);
    glutInitContextProfile(GLUT_CORE_PROFILE);
    glutCreateWindow("Egyptian Artifact Viewer - Academic Edition v2.5");

    std::cout << "[INFO] GLUT initialized" << std::endl;

    GLenum glewStatus = glewInit();
    if (glewStatus != GLEW_OK) {
        std::cerr << "[FATAL] GLEW initialization failed: " << glewGetErrorString(glewStatus) << std::endl;
        return EXIT_FAILURE;
    }

    std::cout << "[INFO] GLEW initialized successfully" << std::endl;
    std::cout << "[INFO] OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "[INFO] GLSL Version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;
    std::cout << "[INFO] Renderer: " << glGetString(GL_RENDERER) << std::endl;

    init();

    std::cout << "[INFO] Entering main loop..." << std::endl;
    std::cout << "[INFO] Interaction mode: VIEW (press N for annotations, M for measurements)" << std::endl;
    std::cout << "===========================================================" << std::endl;

    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutKeyboardFunc(keyDown);
    glutMouseFunc(mouseButton);
    glutMotionFunc(mouseMotion);
    glutMouseWheelFunc(mouseWheel);

    glutMainLoop();
    return 0;
}