#include "Mesh3D.h"
#include <algorithm>


void Mesh3D::addQuad(float x0, float y0, float z0,
    float x1, float y1, float z1,
    float x2, float y2, float z2,
    float x3, float y3, float z3)
{
    Quad q;
    q.p[0][0] = x0; q.p[0][1] = y0; q.p[0][2] = z0;
    q.p[1][0] = x1; q.p[1][1] = y1; q.p[1][2] = z1;
    q.p[2][0] = x2; q.p[2][1] = y2; q.p[2][2] = z2;
    q.p[3][0] = x3; q.p[3][1] = y3; q.p[3][2] = z3;
    quads.push_back(q);
}

void Mesh3D::addRing(float cx, float cy, float r, float t1, float t2, int LON)
{
    for (int j = 0; j < LON; j++) {
        float p1 = 2 * M3D_PI * j / LON;
        float p2 = 2 * M3D_PI * (j + 1) / LON;

        // 4 corners of this spherical quad (local space, centred at origin)
        float x0 = r * cosf(t1) * cosf(p1), y0 = r * sinf(t1), z0 = r * cosf(t1) * sinf(p1);
        float x1 = r * cosf(t1) * cosf(p2), y1 = r * sinf(t1), z1 = r * cosf(t1) * sinf(p2);
        float x2 = r * cosf(t2) * cosf(p2), y2 = r * sinf(t2), z2 = r * cosf(t2) * sinf(p2);
        float x3 = r * cosf(t2) * cosf(p1), y3 = r * sinf(t2), z3 = r * cosf(t2) * sinf(p1);

        addQuad(x0, y0, z0, x1, y1, z1, x2, y2, z2, x3, y3, z3);
    }
}


void Mesh3D::rotate(float x, float y, float z,
    float cosX, float sinX,
    float cosY, float sinY,
    float& ox, float& oy, float& oz)
{
    // Step 1: Rotate around Y axis
    float rx = x * cosY + z * sinY;
    float ry = y;
    float rz = -x * sinY + z * cosY;

    // Step 2: Rotate around X axis (tilt)
    ox = rx;
    oy = ry * cosX - rz * sinX;
    oz = ry * sinX + rz * cosX;
}


float Mesh3D::faceLight(const float a[3], const float b[3], const float c[3])
{
    // Edge vectors
    float u[3] = { b[0] - a[0], b[1] - a[1], b[2] - a[2] };
    float v[3] = { c[0] - a[0], c[1] - a[1], c[2] - a[2] };

    // Cross product = face normal
    float nx = u[1] * v[2] - u[2] * v[1];
    float ny = u[2] * v[0] - u[0] * v[2];
    float nz = u[0] * v[1] - u[1] * v[0];

    float len = sqrtf(nx * nx + ny * ny + nz * nz);
    if (len < 1e-6f) return 0.5f;
    nx /= len; ny /= len; nz /= len;

    // Fixed light direction (normalised)
    constexpr float lx = 0.408f, ly = -0.816f, lz = 0.408f;
    float dot = nx * lx + ny * ly + nz * lz;

    // Ambient 0.25 + diffuse 0.75
    return 0.25f + 0.75f * std::max(0.0f, dot);
}


std::vector<Face> Mesh3D::bake(float cx, float cy,
    float rotX, float rotY,
    float perspective) const
{
    float radX = rotX * M3D_PI / 180.0f;
    float radY = rotY * M3D_PI / 180.0f;

    float cX = cosf(radX), sX = sinf(radX);
    float cY = cosf(radY), sY = sinf(radY);

    std::vector<Face> faces;
    faces.reserve(quads.size());

    for (const Quad& q : quads) {
        Face f;
        float totalZ = 0;

        // Rotated 3D coords (for normal calc)
        float rot3[4][3];

        for (int i = 0; i < 4; i++) {
            float rx, ry, rz;
            rotate(q.p[i][0], q.p[i][1], q.p[i][2], cX, sX, cY, sY, rx, ry, rz);

            rot3[i][0] = rx;
            rot3[i][1] = ry;
            rot3[i][2] = rz;

            // Soft perspective: farther Z slightly shrinks the point
            float scale = perspective / (perspective + rz + 300.0f);

            f.v[i][0] = cx + rx * scale;
            f.v[i][1] = cy + ry * scale;   // screen Y is +down, 3D Y is +up → we keep Qt's coord

            totalZ += rz;
        }

        f.depth = totalZ / 4.0f;
        f.brightness = faceLight(rot3[0], rot3[1], rot3[2]);

        faces.push_back(f);
    }

    // Depth sort: largest Z (furthest back) drawn first
    std::sort(faces.begin(), faces.end(),
        [](const Face& a, const Face& b) { return a.depth > b.depth; });

    return faces;
}