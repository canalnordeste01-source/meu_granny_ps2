#pragma once

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

struct Vec3f {
    float x;
    float y;
    float z;
};

struct SimpleObjMesh {
    std::vector<Vec3f> vertices;
    std::vector<unsigned int> indices;
};

inline bool loadSimpleObj(const char* path, SimpleObjMesh& outMesh) {
    FILE* file = std::fopen(path, "r");
    if (!file) {
        return false;
    }

    outMesh.vertices.clear();
    outMesh.indices.clear();

    char line[512];
    while (std::fgets(line, sizeof(line), file)) {
        if (line[0] == 'v' && line[1] == ' ') {
            Vec3f v{0.0f, 0.0f, 0.0f};
            if (std::sscanf(line + 2, "%f %f %f", &v.x, &v.y, &v.z) == 3) {
                outMesh.vertices.push_back(v);
            }
        } else if (line[0] == 'f' && line[1] == ' ') {
            int idx[3] = {0, 0, 0};
            if (std::sscanf(line + 2, "%d %d %d", &idx[0], &idx[1], &idx[2]) == 3 ||
                std::sscanf(line + 2, "%d/%*[^ ] %d/%*[^ ] %d/%*[^ ]", &idx[0], &idx[1], &idx[2]) == 3 ||
                std::sscanf(line + 2, "%d/%*[^/]/%*[^ ] %d/%*[^/]/%*[^ ] %d/%*[^/]/%*[^ ]", &idx[0], &idx[1], &idx[2]) == 3) {
                for (int i = 0; i < 3; ++i) {
                    int resolved = idx[i] > 0 ? idx[i] - 1 : static_cast<int>(outMesh.vertices.size()) + idx[i];
                    if (resolved >= 0 && resolved < static_cast<int>(outMesh.vertices.size())) {
                        outMesh.indices.push_back(static_cast<unsigned int>(resolved));
                    }
                }
            }
        }
    }

    std::fclose(file);
    return !outMesh.vertices.empty() && !outMesh.indices.empty();
}

inline std::vector<Vec3f> buildDrawVertices(const SimpleObjMesh& mesh) {
    std::vector<Vec3f> drawVerts;
    drawVerts.reserve(mesh.indices.size());
    for (unsigned int idx : mesh.indices) {
        if (idx < mesh.vertices.size()) {
            drawVerts.push_back(mesh.vertices[idx]);
        }
    }
    return drawVerts;
}
