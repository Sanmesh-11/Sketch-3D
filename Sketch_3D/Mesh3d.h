#pragma once
#include <vector>
#include <array>
#include <cmath>

static constexpr float M3D_PI = 3.14159265f;


struct Face {
    std::array<float, 2> v[4]; 
    float depth;              
    float brightness;        
};

class Mesh3D {
public:
   
    void addQuad(float x0, float y0, float z0,
        float x1, float y1, float z1,
        float x2, float y2, float z2,
        float x3, float y3, float z3);

   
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

   
    static void rotate(float x, float y, float z,
        float cosX, float sinX,
        float cosY, float sinY,
        float& ox, float& oy, float& oz);

  
    static float faceLight(const float a[3], const float b[3],
        const float c[3]);
};