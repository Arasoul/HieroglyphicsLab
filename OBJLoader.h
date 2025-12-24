#ifndef OBJ_LOADER_H
#define OBJ_LOADER_H

#include <vector>
#include <string>
#include <glm/glm.hpp>

struct Vertex {
    glm::vec3 position;
    glm::vec3 normal;
    glm::vec2 texCoord;
};

class OBJLoader {
public:
    static bool loadOBJ(const char* path, std::vector<Vertex>& vertices, std::vector<unsigned int>& indices);
    
private:
    static void processVertex(
        const std::vector<int>& vertexIndices,
        const std::vector<int>& normalIndices,
        const std::vector<int>& texCoordIndices,
        const std::vector<glm::vec3>& temp_positions,
        const std::vector<glm::vec3>& temp_normals,
        const std::vector<glm::vec2>& temp_texCoords,
        std::vector<Vertex>& vertices,
        std::vector<unsigned int>& indices
    );
};

#endif
