#include "DataClass.h"
#include <fstream>
#include <cmath>
#include <QDebug>


void DataClass::clear() {
    vertices.clear();
    triangles.clear();
    m_vertexMap.clear();
}

int DataClass::snapToGrid(float value) const {
    return static_cast<int>(std::round(value / VERTEX_TOLERANCE));
}


uint64_t DataClass::makeKey(int gx, int gy, int gz) const {
    uint64_t ux = static_cast<uint64_t>(gx + GRID_OFFSET);
    uint64_t uy = static_cast<uint64_t>(gy + GRID_OFFSET);
    uint64_t uz = static_cast<uint64_t>(gz + GRID_OFFSET);
    return (ux << 42) | (uy << 21) | uz;
}


int DataClass::findOrAdd(float x, float y, float z) {
    int gx = snapToGrid(x);
    int gy = snapToGrid(y);
    int gz = snapToGrid(z);

    uint64_t key = makeKey(gx, gy, gz);

    auto it = m_vertexMap.find(key);
    if (it != m_vertexMap.end())
        return it->second;

    int idx = static_cast<int>(vertices.size());
    vertices.emplace_back(x, y, z);
    m_vertexMap[key] = idx;
    return idx;
}


void DataClass::addTriangle(int a, int b, int c) {
    triangles.emplace_back(a, b, c);
}


bool DataClass::exportSTL(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        qDebug() << "DataClass::exportSTL — cannot open" << filename.c_str();
        return false;
    }

    file << "solid mesh\n";

    for (const Triangle& tri : triangles) {
        const Vertex& v0 = vertices[tri.getA()];
        const Vertex& v1 = vertices[tri.getB()];
        const Vertex& v2 = vertices[tri.getC()];

        // Edge vectors e1 = v1-v0,  e2 = v2-v0
        float e1x = v1.getX() - v0.getX();
        float e1y = v1.getY() - v0.getY();
        float e1z = v1.getZ() - v0.getZ();
        float e2x = v2.getX() - v0.getX();
        float e2y = v2.getY() - v0.getY();
        float e2z = v2.getZ() - v0.getZ();

        // Normal = e1 × e2
        float nx = e1y * e2z - e1z * e2y;
        float ny = e1z * e2x - e1x * e2z;
        float nz = e1x * e2y - e1y * e2x;

        float len = std::sqrt(nx * nx + ny * ny + nz * nz);
        if (len > 1e-8f) { nx /= len; ny /= len; nz /= len; }

        file << "  facet normal " << nx << " " << ny << " " << nz << "\n"
            << "    outer loop\n"
            << "      vertex " << v0.getX() << " " << v0.getY() << " " << v0.getZ() << "\n"
            << "      vertex " << v1.getX() << " " << v1.getY() << " " << v1.getZ() << "\n"
            << "      vertex " << v2.getX() << " " << v2.getY() << " " << v2.getZ() << "\n"
            << "    endloop\n"
            << "  endfacet\n";
    }

    file << "endsolid mesh\n";
    file.close();

    qDebug() << "DataClass::exportSTL — wrote"
        << triangles.size() << "triangles to" << filename.c_str();
    return true;
}


bool DataClass::loadSTL(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        qDebug() << "DataClass::loadSTL — cannot open" << filename.c_str();
        return false;
    }

    clear();

    std::string token;
    float x, y, z;
    int   buf[3];
    int   vCount = 0;

    while (file >> token) {
        if (token == "vertex") {
            file >> x >> y >> z;
            if (vCount < 3)
                buf[vCount++] = findOrAdd(x, y, z);
        }
        else if (token == "endfacet") {
            if (vCount == 3)
                addTriangle(buf[0], buf[1], buf[2]);
            vCount = 0;
        }
    }

    file.close();

    qDebug() << "DataClass::loadSTL — loaded"
        << vertices.size() << "vertices,"
        << triangles.size() << "triangles from"
        << filename.c_str();

    return !triangles.empty();
}


void DataClass::printInfo() const {
    qDebug() << "=== Mesh Info ===";
    qDebug() << "Vertices :" << vertices.size();
    qDebug() << "Triangles:" << triangles.size();
}