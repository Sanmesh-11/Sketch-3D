#include "Rectangle.h"
#include "MeshBuilder.h"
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

// Control points: 0=top-left  1=top-right  2=bottom-right  3=bottom-left
std::vector<QPoint> Rectangle::getControlPoints() const {
    int x1 = std::min(start.x(), end.x()), x2 = std::max(start.x(), end.x());
    int y1 = std::min(start.y(), end.y()), y2 = std::max(start.y(), end.y());
    return { {x1,y1}, {x2,y1}, {x2,y2}, {x1,y2} };
}


void Rectangle::movePoint(int idx, QPoint p) {
    int x1 = std::min(start.x(), end.x()), x2 = std::max(start.x(), end.x());
    int y1 = std::min(start.y(), end.y()), y2 = std::max(start.y(), end.y());

    switch (idx) {
    case 0: x1 = p.x(); y1 = p.y(); break;
    case 1: x2 = p.x(); y1 = p.y(); break;
    case 2: x2 = p.x(); y2 = p.y(); break;
    case 3: x1 = p.x(); y2 = p.y(); break;
    default: return;
    }
    start = { x1, y1 };
    end = { x2, y2 };
}


void Rectangle::build3D(Mesh3D& mesh) const {
    float hw = std::abs(end.x() - start.x()) / 2.0f;
    float hh = std::abs(end.y() - start.y()) / 2.0f;
    float hd = (hw + hh) * 0.4f;

    mesh.addQuad(-hw, -hh, -hd, hw, -hh, -hd, hw, hh, -hd, -hw, hh, -hd); // front
    mesh.addQuad(hw, -hh, hd, -hw, -hh, hd, -hw, hh, hd, hw, hh, hd); // back
    mesh.addQuad(-hw, -hh, hd, -hw, -hh, -hd, -hw, hh, -hd, -hw, hh, hd); // left
    mesh.addQuad(hw, -hh, -hd, hw, -hh, hd, hw, hh, hd, hw, hh, -hd); // right
    mesh.addQuad(-hw, -hh, hd, hw, -hh, hd, hw, -hh, -hd, -hw, -hh, -hd); // top
    mesh.addQuad(-hw, hh, -hd, hw, hh, -hd, hw, hh, hd, -hw, hh, hd); // bottom
}


void Rectangle::buildMesh(DataClass& data) const {
    float w = static_cast<float>(std::abs(end.x() - start.x()));
    float h = static_cast<float>(std::abs(end.y() - start.y()));
    buildCuboid(data, w, h);
}