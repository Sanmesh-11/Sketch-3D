#pragma once
#include "Shape.h"

class Rectangle : public Shape {
public:
    Rectangle(QPoint s);

    void update(QPoint p) override;
    std::vector<float> get2D() const override;
    void build3D(Mesh3D& mesh) const override;
    void buildMesh(DataClass& data) const override;  // STL triangulation
    QPoint center() const override;
    std::vector<QPoint> getControlPoints() const override;
    void movePoint(int idx, QPoint p) override;
};