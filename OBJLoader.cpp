#include "OBJLoader.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <map>

bool OBJLoader::loadOBJ(const char* path, std::vector<Vertex>& vertices, std::vector<unsigned int>& indices)
{
    std::cout << "[INFO] Loading OBJ file: " << path << std::endl;

    std::ifstream file(path);
    if (!file.is_open()) {
        std::cerr << "[ERROR] Failed to open OBJ file: " << path << std::endl;
        return false;
    }

    // Temporary storage for parsed data
    std::vector<glm::vec3> temp_positions;
    std::vector<glm::vec3> temp_normals;
    std::vector<glm::vec2> temp_texCoords;
    std::vector<int> vertexIndices, normalIndices, texCoordIndices;

    std::string line;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        lineNumber++;
        std::istringstream iss(line);
        std::string prefix;
        iss >> prefix;

        if (prefix == "v") {
            // Vertex position
            glm::vec3 position;
            iss >> position.x >> position.y >> position.z;
            temp_positions.push_back(position);
        }
        else if (prefix == "vt") {
            // Texture coordinate
            glm::vec2 texCoord;
            iss >> texCoord.x >> texCoord.y;
            temp_texCoords.push_back(texCoord);
        }
        else if (prefix == "vn") {
            // Normal
            glm::vec3 normal;
            iss >> normal.x >> normal.y >> normal.z;
            temp_normals.push_back(normal);
        }
        else if (prefix == "f") {
            // Face - supports formats: f v1 v2 v3, f v1/vt1 v2/vt2 v3/vt3, f v1/vt1/vn1 v2/vt2/vn2 v3/vt3/vn3
            std::string vertex1, vertex2, vertex3;
            iss >> vertex1 >> vertex2 >> vertex3;

            auto parseFaceVertex = [](const std::string& vertex, int& v, int& vt, int& vn) {
                v = vt = vn = -1;
                size_t pos1 = vertex.find('/');
                if (pos1 == std::string::npos) {
                    // Format: v
                    v = std::stoi(vertex);
                }
                else {
                    v = std::stoi(vertex.substr(0, pos1));
                    size_t pos2 = vertex.find('/', pos1 + 1);
                    if (pos2 == std::string::npos) {
                        // Format: v/vt
                        vt = std::stoi(vertex.substr(pos1 + 1));
                    }
                    else {
                        // Format: v/vt/vn or v//vn
                        if (pos2 > pos1 + 1) {
                            vt = std::stoi(vertex.substr(pos1 + 1, pos2 - pos1 - 1));
                        }
                        vn = std::stoi(vertex.substr(pos2 + 1));
                    }
                }
            };

            int v[3], vt[3], vn[3];
            parseFaceVertex(vertex1, v[0], vt[0], vn[0]);
            parseFaceVertex(vertex2, v[1], vt[1], vn[1]);
            parseFaceVertex(vertex3, v[2], vt[2], vn[2]);

            for (int i = 0; i < 3; i++) {
                vertexIndices.push_back(v[i]);
                texCoordIndices.push_back(vt[i]);
                normalIndices.push_back(vn[i]);
            }
        }
    }

    file.close();

    // Generate normals if not provided
    bool hasNormals = !temp_normals.empty();
    if (!hasNormals) {
        std::cout << "[INFO] No normals found, generating flat normals..." << std::endl;
        temp_normals.resize(temp_positions.size(), glm::vec3(0.0f));
    }

    // Generate texture coordinates if not provided
    bool hasTexCoords = !temp_texCoords.empty();
    if (!hasTexCoords) {
        std::cout << "[INFO] No texture coordinates found, generating default UVs..." << std::endl;
        temp_texCoords.resize(temp_positions.size(), glm::vec2(0.0f));
    }

    // Process vertices using a map to avoid duplicates
    std::map<std::string, unsigned int> uniqueVertices;
    
    for (size_t i = 0; i < vertexIndices.size(); i++) {
        int vIdx = vertexIndices[i] - 1;  // OBJ indices start at 1
        int vtIdx = (texCoordIndices[i] > 0) ? texCoordIndices[i] - 1 : vIdx;
        int vnIdx = (normalIndices[i] > 0) ? normalIndices[i] - 1 : vIdx;

        // Create unique key for this vertex combination
        std::string key = std::to_string(vIdx) + "/" + std::to_string(vtIdx) + "/" + std::to_string(vnIdx);

        auto it = uniqueVertices.find(key);
        if (it != uniqueVertices.end()) {
            // Vertex already exists, reuse index
            indices.push_back(it->second);
        }
        else {
            // New vertex, add to list
            Vertex vertex;
            vertex.position = temp_positions[vIdx];
            vertex.texCoord = (vtIdx >= 0 && vtIdx < temp_texCoords.size()) ? temp_texCoords[vtIdx] : glm::vec2(0.0f);
            vertex.normal = (vnIdx >= 0 && vnIdx < temp_normals.size()) ? temp_normals[vnIdx] : glm::vec3(0.0f, 1.0f, 0.0f);

            unsigned int newIndex = static_cast<unsigned int>(vertices.size());
            vertices.push_back(vertex);
            indices.push_back(newIndex);
            uniqueVertices[key] = newIndex;
        }
    }

    std::cout << "[INFO] OBJ loaded successfully:" << std::endl;
    std::cout << "       - Vertices: " << vertices.size() << std::endl;
    std::cout << "       - Indices: " << indices.size() << std::endl;
    std::cout << "       - Triangles: " << indices.size() / 3 << std::endl;

    return true;
}
