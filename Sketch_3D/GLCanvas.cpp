#include "GLCanvas.h"
#include "Rectangle.h"
#include "Square.h"
#include "Circle.h"
#include <QMouseEvent>
#include <algorithm>

GLCanvas::GLCanvas(QWidget* parent) : QOpenGLWidget(parent) {}

GLCanvas::~GLCanvas() { delete shape; }

void GLCanvas::initializeGL() {
    initializeOpenGLFunctions();
    glClearColor(0.08f, 0.08f, 0.12f, 1.0f);
}

void GLCanvas::setType(Type t) {
    type = t;
    delete shape; shape = nullptr;
    show3D = false;
    mode = DRAW;
    selected = -1;
    update();
}

void GLCanvas::setMode(Mode m) {
    mode = m;
    selected = -1;
    show3D = false;   // always return to 2D when switching modes
    update();
}

void GLCanvas::clearCanvas() {
    delete shape; shape = nullptr;
    show3D = false;
    drawing = false;
    selected = -1;
    type = NONE;
    update();
}

// ─────────────────────────────────────────────────────────────────────────────
//  toggle3DView — flip between 2D wireframe and STATIC 3D
//  No timer, no spin. The shape sits at a fixed (ROT_X, ROT_Y) angle.
// ─────────────────────────────────────────────────────────────────────────────
void GLCanvas::toggle3DView() {
    if (!shape) return;
    show3D = !show3D;
    // When returning from 3D, stay in current mode (don't force DRAW)
    update();
}

// ─────────────────────────────────────────────────────────────────────────────
//  paintGL
// ─────────────────────────────────────────────────────────────────────────────
void GLCanvas::paintGL() {
    glClear(GL_COLOR_BUFFER_BIT);
    if (!shape) return;

    if (show3D) {
        // ── Static 3D — fixed angle, baked once per repaint ──────────────────
        mesh.clear();
        shape->build3D(mesh);
        QPoint c = shape->center();
        auto faces = mesh.bake((float)c.x(), (float)c.y(), ROT_X, ROT_Y);
        drawFaces(faces);

    }
    else {
        // ── 2D wireframe ──────────────────────────────────────────────────────
        auto verts = shape->get2D();
        glColor3f(shape->r, shape->g, shape->b);
        glBegin(GL_LINES);
        for (size_t i = 0; i + 1 < verts.size(); i += 2)
            glVertex2f((verts[i] / width()) * 2.0f - 1.0f,
                -(verts[i + 1] / height()) * 2.0f + 1.0f);
        glEnd();

        if (mode == EDIT) drawControlPoints();
    }
}

void GLCanvas::drawFaces(const std::vector<Face>& faces) {
    int W = width(), H = height();
    auto ndcX = [&](float px) { return  (px / W) * 2.0f - 1.0f; };
    auto ndcY = [&](float py) { return -(py / H) * 2.0f + 1.0f; };

    for (const Face& f : faces) {
        float rr = shape->r * f.brightness;
        float gg = shape->g * f.brightness;
        float bb = shape->b * f.brightness;

        // Filled face — two triangles
        glColor3f(rr, gg, bb);
        glBegin(GL_TRIANGLES);
        glVertex2f(ndcX(f.v[0][0]), ndcY(f.v[0][1]));
        glVertex2f(ndcX(f.v[1][0]), ndcY(f.v[1][1]));
        glVertex2f(ndcX(f.v[2][0]), ndcY(f.v[2][1]));
        glVertex2f(ndcX(f.v[0][0]), ndcY(f.v[0][1]));
        glVertex2f(ndcX(f.v[2][0]), ndcY(f.v[2][1]));
        glVertex2f(ndcX(f.v[3][0]), ndcY(f.v[3][1]));
        glEnd();

        // Silhouette edge — slightly brighter
        glColor3f(std::min(1.0f, rr + 0.15f),
            std::min(1.0f, gg + 0.15f),
            std::min(1.0f, bb + 0.15f));
        glBegin(GL_LINE_LOOP);
        glVertex2f(ndcX(f.v[0][0]), ndcY(f.v[0][1]));
        glVertex2f(ndcX(f.v[1][0]), ndcY(f.v[1][1]));
        glVertex2f(ndcX(f.v[2][0]), ndcY(f.v[2][1]));
        glVertex2f(ndcX(f.v[3][0]), ndcY(f.v[3][1]));
        glEnd();
    }
}

// ─────────────────────────────────────────────────────────────────────────────
//  drawControlPoints — yellow dots + cross-hair at each handle
// ─────────────────────────────────────────────────────────────────────────────
void GLCanvas::drawControlPoints() {
    auto pts = shape->getControlPoints();

    for (int i = 0; i < (int)pts.size(); i++) {
        float nx = (pts[i].x() / (float)width()) * 2.0f - 1.0f;
        float ny = -(pts[i].y() / (float)height()) * 2.0f + 1.0f;

        // Highlight selected handle in white, others in yellow
        if (i == selected)
            glColor3f(1.0f, 1.0f, 1.0f);
        else
            glColor3f(1.0f, 0.85f, 0.0f);

        // Draw a larger visible square around the handle
        float d = 8.0f / width();
        float e = 8.0f / height();
        glBegin(GL_LINE_LOOP);
        glVertex2f(nx - d, ny - e);
        glVertex2f(nx + d, ny - e);
        glVertex2f(nx + d, ny + e);
        glVertex2f(nx - d, ny + e);
        glEnd();

        // Filled dot in the centre
        glPointSize(6.0f);
        glBegin(GL_POINTS);
        glVertex2f(nx, ny);
        glEnd();
    }
}

// ─────────────────────────────────────────────────────────────────────────────
//  Mouse events
// ─────────────────────────────────────────────────────────────────────────────
void GLCanvas::mousePressEvent(QMouseEvent* e) {
    if (show3D) return;   // 3D view is non-interactive

    if (mode == DRAW) {
        drawing = true;
        delete shape; shape = nullptr;
        if (type == RECT)   shape = new Rectangle(e->pos());
        if (type == SQUARE) shape = new Square(e->pos());
        if (type == CIRCLE) shape = new Circle(e->pos());

    }
    else if (mode == EDIT && shape) {
        auto pts = shape->getControlPoints();
        selected = -1;

        // Larger hit radius (20px) so handles are easy to grab
        const int HIT = 20;
        for (int i = 0; i < (int)pts.size(); i++) {
            int dx = pts[i].x() - e->pos().x();
            int dy = pts[i].y() - e->pos().y();
            if (dx * dx + dy * dy <= HIT * HIT) {
                selected = i;
                break;
            }
        }
        update();
    }
}

void GLCanvas::mouseMoveEvent(QMouseEvent* e) {
    if (show3D) return;

    if (mode == DRAW && drawing && shape) {
        shape->update(e->pos());
        update();
    }
    else if (mode == EDIT && selected >= 0 && shape) {
        shape->movePoint(selected, e->pos());
        update();
    }
}

void GLCanvas::mouseReleaseEvent(QMouseEvent*) {
    if (mode == DRAW && drawing && shape) {
        drawing = false;
        show3D = true;    // auto-show 3D after drawing
    }
    selected = -1;
    update();
}