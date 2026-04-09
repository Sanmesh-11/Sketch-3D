#include "Square.h"
#include "MeshBuilder.h"
#include <algorithm>
#include <cmath>

Square::Square(QPoint s) {
    start = end = s;
    r = (rand() % 100) / 100.0f;
    g = (rand() % 100) / 100.0f;
    b = (rand() % 100) / 100.0f;
}

void Square::update(QPoint p) {
    int dx = p.x() - start.x(), dy = p.y() - start.y();
    int side = std::min(std::abs(dx), std::abs(dy));
    end = QPoint(start.x() + (dx >= 0 ? side : -side),
        start.y() + (dy >= 0 ? side : -side));
}

std::vector<float> Square::get2D() const {
    int x1 = std::min(start.x(), end.x()), x2 = std::max(start.x(), end.x());
    int y1 = std::min(start.y(), end.y()), y2 = std::max(start.y(), end.y());
    float fx1 = x1, fx2 = x2, fy1 = y1, fy2 = y2;
    return {
        fx1,fy1, fx2,fy1,   // top
        fx2,fy1, fx2,fy2,   // right
        fx2,fy2, fx1,fy2,   // bottom
        fx1,fy2, fx1,fy1    // left
    };
}

QPoint Square::center() const {
    return { (start.x() + end.x()) / 2, (start.y() + end.y()) / 2 };
}

// Control points: 0=top-left  1=top-right  2=bottom-right  3=bottom-left
std::vector<QPoint> Square::getControlPoints() const {
    int x1 = std::min(start.x(), end.x()), x2 = std::max(start.x(), end.x());
    int y1 = std::min(start.y(), end.y()), y2 = std::max(start.y(), end.y());
    return { {x1,y1}, {x2,y1}, {x2,y2}, {x1,y2} };
}


void Square::movePoint(int idx, QPoint p) {
    int x1 = std::min(start.x(), end.x()), x2 = std::max(start.x(), end.x());
    int y1 = std::min(start.y(), end.y()), y2 = std::max(start.y(), end.y());

    QPoint anchor;
    switch (idx) {
    case 0: anchor = { x2, y2 }; break; // drag top-left  → fix bottom-right
    case 1: anchor = { x1, y2 }; break; // drag top-right → fix bottom-left
    case 2: anchor = { x1, y1 }; break; // drag bot-right → fix top-left
    case 3: anchor = { x2, y1 }; break; // drag bot-left  → fix top-right
    default: return;
    }

<<<<<<< HEAD
=======

>>>>>>> 7e08aafc7ab5321182d5c1c031052ce143cd6e93
    int dx = p.x() - anchor.x();
    int dy = p.y() - anchor.y();
    int side = std::max(4, std::min(std::abs(dx), std::abs(dy)));

    int sx = (dx >= 0) ? side : -side;
    int sy = (dy >= 0) ? side : -side;

    start = { std::min(anchor.x(), anchor.x() + sx),
              std::min(anchor.y(), anchor.y() + sy) };
    end = { std::max(anchor.x(), anchor.x() + sx),
              std::max(anchor.y(), anchor.y() + sy) };
}


void Square::build3D(Mesh3D& mesh) const {
    float s = std::abs(end.x() - start.x()) / 2.0f;

<<<<<<< HEAD
    mesh.addQuad(-s, -s, -s, s, -s, -s, s, s, -s, -s, s, -s); // front
    mesh.addQuad(s, -s, s, -s, -s, s, -s, s, s, s, s, s); // back
    mesh.addQuad(-s, -s, s, -s, -s, -s, -s, s, -s, -s, s, s); // left
    mesh.addQuad(s, -s, -s, s, -s, s, s, s, s, s, s, -s); // right
    mesh.addQuad(-s, -s, s, s, -s, s, s, -s, -s, -s, -s, -s); // top
    mesh.addQuad(-s, s, -s, s, s, -s, s, s, s, -s, s, s); // bottom
}


void Square::buildMesh(DataClass& data) const {
    float side = static_cast<float>(std::abs(end.x() - start.x()));
    buildCube(data, side);
}
=======
    mesh.addQuad(-s, -s, -s, s, -s, -s, s, s, -s, -s, s, -s);  // front
    mesh.addQuad(s, -s, s, -s, -s, s, -s, s, s, s, s, s);  // back
    mesh.addQuad(-s, -s, s, -s, -s, -s, -s, s, -s, -s, s, s);  // left
    mesh.addQuad(s, -s, -s, s, -s, s, s, s, s, s, s, -s);  // right
    mesh.addQuad(-s, -s, s, s, -s, s, s, -s, -s, -s, -s, -s);  // top
    mesh.addQuad(-s, s, -s, s, s, -s, s, s, s, -s, s, s);  // bottom
}
>>>>>>> 7e08aafc7ab5321182d5c1c031052ce143cd6e93
