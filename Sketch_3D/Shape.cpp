#pragma once
#include <QPoint>
#include <vector>

class Shape
{
public:
    virtual ~Shape() {}

    virtual void update(const QPoint& p) = 0;
    virtual std::vector<float> get2D() const = 0;
    virtual std::vector<float> get3D(float angle) const = 0;

protected:
    QPoint start;
    QPoint end;
};