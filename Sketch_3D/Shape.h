#pragma once
#include <QPoint>
#include <vector>
#include "DataClass.h"


#include "Mesh3D.h"

class Shape {
public:
    virtual ~Shape() {}

    virtual void update(QPoint p) = 0;

    virtual std::vector<float> get2D() const = 0;


    virtual void build3D(Mesh3D& mesh) const = 0;

  
    virtual void buildMesh(DataClass& data) const = 0;

    // Screen-space center of the shape
    virtual QPoint center() const = 0;

    // Edit mode handle interface
    virtual std::vector<QPoint> getControlPoints() const = 0;
    virtual void movePoint(int idx, QPoint p) = 0;

    float r = 1.0f, g = 1.0f, b = 1.0f;

protected:
    QPoint start, end;
};