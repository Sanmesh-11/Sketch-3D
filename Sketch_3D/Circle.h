#pragma once
#include "Shape.h"

class Circle : public Shape {
public:
    Circle(QPoint s);

    void update(QPoint p) override;
    std::vector<float> get2D() const override;
    void build3D(Mesh3D& mesh) const override;
    void buildMesh(DataClass& data) const override;  // STL triangulation
    QPoint center() const override;
    std::vector<QPoint> getControlPoints() const override;
    void movePoint(int idx, QPoint p) override;

private:
    static constexpr int LAT = 20;
    static constexpr int LON = 20;
    float radius() const;
};