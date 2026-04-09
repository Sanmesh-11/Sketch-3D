#pragma once
#include <QOpenGLWidget>
#include <QOpenGLFunctions>
#include <QString>
#include "Shape.h"
#include "Mesh3D.h"
#include "DataClass.h"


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

 
    bool exportSTL(const QString& path);

   
    bool loadSTL(const QString& path);

    bool hasShape() const { return shape != nullptr || m_stlLoaded; }

protected:
    void initializeGL() override;
    void paintGL() override;

    void mousePressEvent(QMouseEvent*) override;
    void mouseMoveEvent(QMouseEvent*) override;
    void mouseReleaseEvent(QMouseEvent*) override;

private:
    void drawFaces(const std::vector<Face>& faces);
    void drawLoadedSTL();
    void drawControlPoints();

    // Drawn shape (Rectangle / Square / Circle)
    Shape* shape = nullptr;
    Mesh3D  mesh;               // quad mesh for painter's-algorithm 3D

    // Loaded STL state
    DataClass m_loadedMesh;     // triangle soup from loadSTL()
    bool      m_stlLoaded = false;

    Type    type = NONE;
    Mode    mode = DRAW;

    bool    drawing = false;
    bool    show3D = false;
    int     selected = -1;

    // Fixed viewing angles (no spin)
    static constexpr float ROT_X = 22.0f;
    static constexpr float ROT_Y = 35.0f;
};