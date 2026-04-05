#pragma once
#include <QPoint>
#include <vector>
#include "Mesh3D.h"


class Shape {
public:
    virtual ~Shape() {}

    virtual void update(QPoint p) = 0;

   
    virtual std::vector<float> get2D() const = 0;

   
    virtual void build3D(Mesh3D& mesh) const = 0;

   
    virtual QPoint center() const = 0;

   
    virtual std::vector<QPoint> getControlPoints() const = 0;
    virtual void movePoint(int idx, QPoint p) = 0;

    float r = 1.0f, g = 1.0f, b = 1.0f;

protected:
    QPoint start, end;
};