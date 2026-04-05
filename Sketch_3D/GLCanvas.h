#pragma once
#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include "Shape.h"
#include "Mesh3D.h"

// No QTimer needed — 3D is static (fixed angle, no spin)
class GLCanvas : public QOpenGLWidget, protected QOpenGLFunctions {
public:
    enum Type { NONE, RECT, SQUARE, CIRCLE };
    enum Mode { DRAW, EDIT };

    GLCanvas(QWidget* parent = nullptr);
    ~GLCanvas();

    void setType(Type t);
    void setMode(Mode m);
    void clearCanvas();
    void toggle3DView();

protected:
    void initializeGL() override;
    void paintGL() override;

    void mousePressEvent(QMouseEvent*) override;
    void mouseMoveEvent(QMouseEvent*) override;
    void mouseReleaseEvent(QMouseEvent*) override;

private:
    void drawFaces(const std::vector<Face>& faces);
    void drawControlPoints();

    Shape* shape = nullptr;
    Mesh3D  mesh;

    Type    type = NONE;
    Mode    mode = DRAW;

    bool drawing = false;
    bool show3D = false;
    int  selected = -1;

    // Fixed 3D viewing angles — no animation, no timer
    static constexpr float ROT_X = 22.0f;   // tilt down so top face is visible
    static constexpr float ROT_Y = 35.0f;   // side angle so depth is visible
};