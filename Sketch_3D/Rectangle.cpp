#include "Rectangle.h"
#include <algorithm>
#include <cmath>

Rectangle::Rectangle(QPoint s) {
    start = end = s;
    r = (rand() % 100) / 100.0f;
    g = (rand() % 100) / 100.0f;
    b = (rand() % 100) / 100.0f;
}

void Rectangle::update(QPoint p) { end = p; }

std::vector<float> Rectangle::get2D() const {
    float x1 = std::min(start.x(), end.x()), x2 = std::max(start.x(), end.x());
    float y1 = std::min(start.y(), end.y()), y2 = std::max(start.y(), end.y());
    return { x1,y1, x2,y1,  x2,y1, x2,y2,  x2,y2, x1,y2,  x1,y2, x1,y1 };
}

QPoint Rectangle::center() const {
    return { (start.x() + end.x()) / 2, (start.y() + end.y()) / 2 };
}

std::vector<QPoint> Rectangle::getControlPoints() const {
    return { start, {end.x(), start.y()}, end, {start.x(), end.y()} };
}

void Rectangle::movePoint(int idx, QPoint p) {
    if (idx == 0) start = p;
    if (idx == 2) end = p;
}


void Rectangle::build3D(Mesh3D& mesh) const {
    float hw = std::abs(end.x() - start.x()) / 2.0f;
    float hh = std::abs(end.y() - start.y()) / 2.0f;
    float hd = (hw + hh) * 0.4f;   // depth proportional to face size

    // 6 faces as quads, counter-clockwise winding from outside
    // Front face  (z = -hd)
    mesh.addQuad(-hw, -hh, -hd, hw, -hh, -hd, hw, hh, -hd, -hw, hh, -hd);
    // Back face   (z = +hd)
    mesh.addQuad(hw, -hh, hd, -hw, -hh, hd, -hw, hh, hd, hw, hh, hd);
    // Left face   (x = -hw)
    mesh.addQuad(-hw, -hh, hd, -hw, -hh, -hd, -hw, hh, -hd, -hw, hh, hd);
    // Right face  (x = +hw)
    mesh.addQuad(hw, -hh, -hd, hw, -hh, hd, hw, hh, hd, hw, hh, -hd);
    // Top face    (y = -hh)
    mesh.addQuad(-hw, -hh, hd, hw, -hh, hd, hw, -hh, -hd, -hw, -hh, -hd);
    // Bottom face (y = +hh)
    mesh.addQuad(-hw, hh, -hd, hw, hh, -hd, hw, hh, hd, -hw, hh, hd);
}