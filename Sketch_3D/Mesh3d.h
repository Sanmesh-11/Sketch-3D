#pragma once
#include <vector>
#include <array>
#include <cmath>



static constexpr float M3D_PI = 3.14159265f;

// A single projected face ready for drawing (screen-space quad → 2 triangles)
struct Face {
    std::array<float, 2> v[4]; // 4 projected screen points (x,y pairs)
    float depth;               // average Z after rotation (for sort)
    float brightness;          // simple diffuse: dot(faceNormal, lightDir)
};

class Mesh3D {
public:

    void addQuad(float x0, float y0, float z0,
        float x1, float y1, float z1,
        float x2, float y2, float z2,
        float x3, float y3, float z3);

    // Add a latitude ring slice (for sphere generation)
    // t1/t2 = latitude angles, LON = number of longitude divisions
    void addRing(float cx, float cy, float r, float t1, float t2, int LON);


    std::vector<Face> bake(float cx, float cy,
        float rotX, float rotY,
        float perspective = 600.0f) const;

    void clear() { quads.clear(); }

private:
    struct Quad {
        float p[4][3]; 
    };

    std::vector<Quad> quads;

    // Rotate point (x,y,z) by rotX then rotY, return rotated coords
    static void rotate(float x, float y, float z,
        float cosX, float sinX,
        float cosY, float sinY,
        float& ox, float& oy, float& oz);

    // Compute face brightness from normal (simple Lambertian)
    static float faceLight(const float a[3], const float b[3],
        const float c[3]);
};