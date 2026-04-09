#include "GLCanvas.h"
#include "Rectangle.h"
#include "Square.h"
#include "Circle.h"
#include "MeshBuilder.h"
#include <QMouseEvent>
#include <cmath>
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
    m_stlLoaded = false;
    m_loadedMesh.clear();
    show3D = false;
    mode = DRAW;
    selected = -1;
    update();
}

void GLCanvas::setMode(Mode m) {
    mode = m;
    selected = -1;
    show3D = false;
    update();
}

void GLCanvas::clearCanvas() {
    delete shape; shape = nullptr;
    m_stlLoaded = false;
    m_loadedMesh.clear();
    show3D = false;
    drawing = false;
    selected = -1;
    type = NONE;
    update();
}

<<<<<<< HEAD
=======

>>>>>>> 7e08aafc7ab5321182d5c1c031052ce143cd6e93
void GLCanvas::toggle3DView() {
    if (!shape && !m_stlLoaded) return;
    show3D = !show3D;
<<<<<<< HEAD
=======
  
>>>>>>> 7e08aafc7ab5321182d5c1c031052ce143cd6e93
    update();
}


<<<<<<< HEAD
bool GLCanvas::exportSTL(const QString& path) {
    if (!shape) return false;

    DataClass data;
    shape->buildMesh(data);             // triangulate current drawn shape
    data.printInfo();                   // debug: vertex + triangle counts
    return data.exportSTL(path.toStdString());
}

bool GLCanvas::loadSTL(const QString& path) {
    DataClass tmp;
    if (!tmp.loadSTL(path.toStdString())) return false;

    // Accept the loaded mesh
    m_loadedMesh = std::move(tmp);
    m_stlLoaded = true;

    // Clear drawn shape — STL is now the active content
    delete shape; shape = nullptr;
    mode = DRAW;
    selected = -1;
    show3D = true;    // show immediately in 3D

    m_loadedMesh.printInfo();
    update();
    return true;
}


=======
>>>>>>> 7e08aafc7ab5321182d5c1c031052ce143cd6e93
void GLCanvas::paintGL() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Loaded STL path 
    if (m_stlLoaded) {
        drawLoadedSTL();
        return;
    }

    if (!shape) return;

    if (show3D) {
<<<<<<< HEAD
        // ── Drawn shape 3D path (Mesh3D quad renderer) ────────────────────
=======
    
>>>>>>> 7e08aafc7ab5321182d5c1c031052ce143cd6e93
        mesh.clear();
        shape->build3D(mesh);
        QPoint c = shape->center();
        auto faces = mesh.bake((float)c.x(), (float)c.y(), ROT_X, ROT_Y);
        drawFaces(faces);
    }
    else {
<<<<<<< HEAD
        // 2D wireframe
=======
    
>>>>>>> 7e08aafc7ab5321182d5c1c031052ce143cd6e93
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


void GLCanvas::drawLoadedSTL() {
    if (m_loadedMesh.triangles.empty()) return;

    // ── Step 1: Compute bounding box ─────────────────────────────────────────
    float xMin = 1e9f, xMax = -1e9f;
    float yMin = 1e9f, yMax = -1e9f;
    float zMin = 1e9f, zMax = -1e9f;

    for (const Vertex& v : m_loadedMesh.vertices) {
        xMin = std::min(xMin, v.getX()); xMax = std::max(xMax, v.getX());
        yMin = std::min(yMin, v.getY()); yMax = std::max(yMax, v.getY());
        zMin = std::min(zMin, v.getZ()); zMax = std::max(zMax, v.getZ());
    }

    float cx = (xMin + xMax) / 2.0f;
    float cy = (yMin + yMax) / 2.0f;
    float cz = (zMin + zMax) / 2.0f;

    float extX = (xMax - xMin) / 2.0f;
    float extY = (yMax - yMin) / 2.0f;
    float extZ = (zMax - zMin) / 2.0f;
    float maxExt = std::max({ extX, extY, extZ, 1.0f });

    // Scale so the mesh fits inside ~40% of the smaller viewport dimension
    float targetPx = std::min(width(), height()) * 0.40f;
    float scale = targetPx / maxExt;

    // Screen center
    float scx = width() / 2.0f;
    float scy = height() / 2.0f;

    // ── Step 2: Rotate using same angles as drawn shapes ──────────────────────
    float radX = ROT_X * 3.14159265f / 180.0f;
    float radY = ROT_Y * 3.14159265f / 180.0f;
    float cosX = std::cos(radX), sinX = std::sin(radX);
    float cosY = std::cos(radY), sinY = std::sin(radY);

    auto rotateVert = [&](float x, float y, float z,
        float& ox, float& oy) {
            // Centre in model space
            x -= cx; y -= cy; z -= cz;
            // Scale
            x *= scale; y *= scale; z *= scale;
            // Y rotation (spin)
            float rx = x * cosY + z * sinY;
            float ry = y;
            float rz = -x * sinY + z * cosY;
            // X rotation (tilt)
            float fx = rx;
            float fy = ry * cosX - rz * sinX;
            float fz = ry * sinX + rz * cosX;
            // Soft perspective
            float psc = 600.0f / (600.0f + fz + 300.0f);
            ox = scx + fx * psc;
            oy = scy + fy * psc;
        };

    // ── Step 3: Draw triangles ────────────────────────────────────────────────
    int total = static_cast<int>(m_loadedMesh.triangles.size());

    glBegin(GL_TRIANGLES);
    for (int t = 0; t < total; t++) {
        const Triangle& tri = m_loadedMesh.triangles[t];
        const Vertex& va = m_loadedMesh.vertices[tri.getA()];
        const Vertex& vb = m_loadedMesh.vertices[tri.getB()];
        const Vertex& vc = m_loadedMesh.vertices[tri.getC()];

        // Face-index brightness gradient
        float shade = 0.30f + 0.70f * (float)t / total;
        glColor3f(0.55f * shade, 0.75f * shade, 0.95f * shade);

        float ox, oy;

        rotateVert(va.getX(), va.getY(), va.getZ(), ox, oy);
        glVertex2f((ox / width()) * 2.0f - 1.0f, -(oy / height()) * 2.0f + 1.0f);

        rotateVert(vb.getX(), vb.getY(), vb.getZ(), ox, oy);
        glVertex2f((ox / width()) * 2.0f - 1.0f, -(oy / height()) * 2.0f + 1.0f);

        rotateVert(vc.getX(), vc.getY(), vc.getZ(), ox, oy);
        glVertex2f((ox / width()) * 2.0f - 1.0f, -(oy / height()) * 2.0f + 1.0f);
    }
    glEnd();
}

// ─────────────────────────────────────────────────────────────────────────────
//  drawFaces — painter's-algorithm renderer for drawn shapes (Mesh3D quads)
// ─────────────────────────────────────────────────────────────────────────────
void GLCanvas::drawFaces(const std::vector<Face>& faces) {
    int W = width(), H = height();
    auto ndcX = [&](float px) { return  (px / W) * 2.0f - 1.0f; };
    auto ndcY = [&](float py) { return -(py / H) * 2.0f + 1.0f; };

    for (const Face& f : faces) {
        float rr = shape->r * f.brightness;
        float gg = shape->g * f.brightness;
        float bb = shape->b * f.brightness;

        glColor3f(rr, gg, bb);
        glBegin(GL_TRIANGLES);
        glVertex2f(ndcX(f.v[0][0]), ndcY(f.v[0][1]));
        glVertex2f(ndcX(f.v[1][0]), ndcY(f.v[1][1]));
        glVertex2f(ndcX(f.v[2][0]), ndcY(f.v[2][1]));
        glVertex2f(ndcX(f.v[0][0]), ndcY(f.v[0][1]));
        glVertex2f(ndcX(f.v[2][0]), ndcY(f.v[2][1]));
        glVertex2f(ndcX(f.v[3][0]), ndcY(f.v[3][1]));
        glEnd();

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


void GLCanvas::drawControlPoints() {
    auto pts = shape->getControlPoints();
    for (int i = 0; i < (int)pts.size(); i++) {
        float nx = (pts[i].x() / (float)width()) * 2.0f - 1.0f;
        float ny = -(pts[i].y() / (float)height()) * 2.0f + 1.0f;

        glColor3f(i == selected ? 1.0f : 1.0f,
            i == selected ? 1.0f : 0.85f,
            i == selected ? 1.0f : 0.0f);

        float d = 8.0f / width(), e = 8.0f / height();
        glBegin(GL_LINE_LOOP);
        glVertex2f(nx - d, ny - e); glVertex2f(nx + d, ny - e);
        glVertex2f(nx + d, ny + e); glVertex2f(nx - d, ny + e);
        glEnd();
        glPointSize(6.0f);
        glBegin(GL_POINTS); glVertex2f(nx, ny); glEnd();
    }
}


void GLCanvas::mousePressEvent(QMouseEvent* e) {
    if (show3D || m_stlLoaded) return;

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
        const int HIT = 20;
        for (int i = 0; i < (int)pts.size(); i++) {
            int dx = pts[i].x() - e->pos().x();
            int dy = pts[i].y() - e->pos().y();
            if (dx * dx + dy * dy <= HIT * HIT) { selected = i; break; }
        }
        update();
    }
}

void GLCanvas::mouseMoveEvent(QMouseEvent* e) {
    if (show3D || m_stlLoaded) return;
    if (mode == DRAW && drawing && shape)
    {
        shape->update(e->pos()); update();
    }
    else if (mode == EDIT && selected >= 0 && shape)
    {
        shape->movePoint(selected, e->pos()); update();
    }
}

void GLCanvas::mouseReleaseEvent(QMouseEvent*) {
    if (mode == DRAW && drawing && shape) {
        drawing = false;
        show3D = true;
    }
    selected = -1;
    update();
}
