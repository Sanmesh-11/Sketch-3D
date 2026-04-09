#pragma once
#include <vector>
#include <string>
#include <unordered_map>
#include "Vertex.h"
#include "Triangle.h"


static constexpr float  VERTEX_TOLERANCE = 0.001f;
static constexpr int    GRID_OFFSET = 1 << 20; // 1,048,576 — enough for ±500/0.001

class DataClass {
public:
    std::vector<Vertex>   vertices;
    std::vector<Triangle> triangles;

    void clear();

    // Find or insert vertex — O(1) average with integer hash key
    int findOrAdd(float x, float y, float z);

    void addTriangle(int a, int b, int c);

    bool exportSTL(const std::string& filename) const;
    bool loadSTL(const std::string& filename);
    void printInfo() const;

private:
    
    std::unordered_map<uint64_t, int> m_vertexMap;


    int snapToGrid(float value) const;

    // Pack three signed grid ints into one uint64_t key (no string, no alloc)
    uint64_t makeKey(int gx, int gy, int gz) const;
};