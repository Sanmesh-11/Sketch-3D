#include "Circle.h"
#include "MeshBuilder.h"
#include <cmath>
#include <algorithm>

Circle::Circle(QPoint s) {
    start = end = s;
    r = (rand() % 100) / 100.0f;
    g = (rand() % 100) / 100.0f;
    b = (rand() % 100) / 100.0f;
}

void Circle::update(QPoint p) { end = p; }

float Circle::radius() const {
    return std::min(std::abs(end.x() - start.x()),
        std::abs(end.y() - start.y())) / 2.0f;
}

std::vector<float> Circle::get2D() const {
    float cx = (start.x() + end.x()) / 2.0f;
    float cy = (start.y() + end.y()) / 2.0f;
    float rad = radius();
    constexpr int SEG = 60;
    std::vector<float> v;
    v.reserve(SEG * 4);
    for (int i = 0; i < SEG; i++) {
        float t1 = 2.0f * M3D_PI * i / SEG;
        float t2 = 2.0f * M3D_PI * (i + 1) / SEG;
        v.push_back(cx + rad * cosf(t1)); v.push_back(cy + rad * sinf(t1));
        v.push_back(cx + rad * cosf(t2)); v.push_back(cy + rad * sinf(t2));
    }
    return v;
}

QPoint Circle::center() const {
    return { (start.x() + end.x()) / 2, (start.y() + end.y()) / 2 };
}

std::vector<QPoint> Circle::getControlPoints() const {
    float cx = (start.x() + end.x()) / 2.0f;
    float cy = (start.y() + end.y()) / 2.0f;
    return { QPoint((int)cx, (int)cy), end };
}

void Circle::movePoint(int idx, QPoint p) {
    if (idx == 0) {
        // Move center — translate both start and end
        QPoint diff = p - center();
        start += diff;
        end += diff;
    }
    else {
        // Move radius handle — only end changes
        end = p;
    }
}


void Circle::build3D(Mesh3D& mesh) const {
    float rad = radius();
    for (int i = 0; i < LAT; i++) {
        float t1 = M3D_PI * i / LAT - M3D_PI / 2.0f;
        float t2 = M3D_PI * (i + 1) / LAT - M3D_PI / 2.0f;
        mesh.addRing(0.0f, 0.0f, rad, t1, t2, LON);
    }
}



void Circle::buildMesh(DataClass& data) const {
    buildSphere(data, radius(), 32);
}