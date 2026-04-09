#include "MeshBuilder.h"
#include <cmath>
#include <vector>

static constexpr float MB_PI = 3.14159265f;


void buildCuboid(DataClass& mesh, float w, float h) {
    mesh.clear();
    mesh.vertices.reserve(8);
    mesh.triangles.reserve(12);

    float hw = w / 2.0f;
    float hh = h / 2.0f;
    float hd = (hw + hh) * 0.4f;

    // Front  (z = +hd)
    int v0 = mesh.findOrAdd(-hw, hh, hd);  // top-left
    int v1 = mesh.findOrAdd(hw, hh, hd);  // top-right
    int v2 = mesh.findOrAdd(hw, -hh, hd);  // bot-right
    int v3 = mesh.findOrAdd(-hw, -hh, hd);  // bot-left

    // Back   (z = -hd)
    int v4 = mesh.findOrAdd(-hw, hh, -hd);
    int v5 = mesh.findOrAdd(hw, hh, -hd);
    int v6 = mesh.findOrAdd(hw, -hh, -hd);
    int v7 = mesh.findOrAdd(-hw, -hh, -hd);

    mesh.addTriangle(v0, v3, v2);  mesh.addTriangle(v0, v2, v1);  // front
    mesh.addTriangle(v5, v6, v7);  mesh.addTriangle(v5, v7, v4);  // back
    mesh.addTriangle(v4, v7, v3);  mesh.addTriangle(v4, v3, v0);  // left
    mesh.addTriangle(v1, v2, v6);  mesh.addTriangle(v1, v6, v5);  // right
    mesh.addTriangle(v4, v0, v1);  mesh.addTriangle(v4, v1, v5);  // top
    mesh.addTriangle(v3, v7, v6);  mesh.addTriangle(v3, v6, v2);  // bottom
}


void buildCube(DataClass& mesh, float side) {
    mesh.clear();
    mesh.vertices.reserve(8);
    mesh.triangles.reserve(12);

    float s = side / 2.0f;

    int v0 = mesh.findOrAdd(-s, s, s);
    int v1 = mesh.findOrAdd(s, s, s);
    int v2 = mesh.findOrAdd(s, -s, s);
    int v3 = mesh.findOrAdd(-s, -s, s);
    int v4 = mesh.findOrAdd(-s, s, -s);
    int v5 = mesh.findOrAdd(s, s, -s);
    int v6 = mesh.findOrAdd(s, -s, -s);
    int v7 = mesh.findOrAdd(-s, -s, -s);

    mesh.addTriangle(v0, v3, v2);  mesh.addTriangle(v0, v2, v1);  // front
    mesh.addTriangle(v5, v6, v7);  mesh.addTriangle(v5, v7, v4);  // back
    mesh.addTriangle(v4, v7, v3);  mesh.addTriangle(v4, v3, v0);  // left
    mesh.addTriangle(v1, v2, v6);  mesh.addTriangle(v1, v6, v5);  // right
    mesh.addTriangle(v4, v0, v1);  mesh.addTriangle(v4, v1, v5);  // top
    mesh.addTriangle(v3, v7, v6);  mesh.addTriangle(v3, v6, v2);  // bottom
}


void buildSphere(DataClass& mesh, float radius, int segments) {
    mesh.clear();
    mesh.vertices.reserve((segments + 1) * (segments + 1));
    mesh.triangles.reserve(segments * segments * 2);

    // Build (segments+1)×(segments+1) grid of vertex indices
    std::vector<std::vector<int>> grid(segments + 1,
        std::vector<int>(segments + 1));

    for (int i = 0; i <= segments; i++) {
        float phi = -MB_PI / 2.0f + MB_PI * float(i) / float(segments);
        float cosPhi = std::cos(phi);
        float sinPhi = std::sin(phi);

        for (int j = 0; j <= segments; j++) {
            float theta = 2.0f * MB_PI * float(j) / float(segments);

            float x = radius * cosPhi * std::cos(theta);
            float y = radius * sinPhi;
            float z = radius * cosPhi * std::sin(theta);

            grid[i][j] = mesh.findOrAdd(x, y, z);
        }
    }

    // Two CCW triangles per grid cell — outward normals
    for (int i = 0; i < segments; i++) {
        for (int j = 0; j < segments; j++) {
            int v00 = grid[i][j];  // bottom-left
            int v01 = grid[i][j + 1];  // bottom-right
            int v10 = grid[i + 1][j];  // top-left
            int v11 = grid[i + 1][j + 1];  // top-right

            // Triangle 1: bottom-left → bottom-right → top-right  (CCW outward)
            mesh.addTriangle(v00, v01, v11);
            // Triangle 2: bottom-left → top-right → top-left      (CCW outward)
            mesh.addTriangle(v00, v11, v10);
        }
    }
}