#include "MainWindow.h"
#include "GLCanvas.h"
#include <QMenuBar>
#include <QAction>

MainWindow::MainWindow()
{
    canvas = new GLCanvas(this);
    setCentralWidget(canvas);
    resize(900, 700);
    setWindowTitle("Sketch 3D");

    // ─ DRAW MENU ─
    auto* drawMenu = menuBar()->addMenu("Draw");

    drawMenu->addAction("Rectangle", [=]() {
        canvas->setType(GLCanvas::RECT);
        editAction->setChecked(false);
        view3DAction->setChecked(false);
        });

    drawMenu->addAction("Square", [=]() {
        canvas->setType(GLCanvas::SQUARE);
        editAction->setChecked(false);
        view3DAction->setChecked(false);
        });

    drawMenu->addAction("Circle", [=]() {
        canvas->setType(GLCanvas::CIRCLE);
        editAction->setChecked(false);
        view3DAction->setChecked(false);
        });

    // ─ OPTIONS MENU ─
    auto* optMenu = menuBar()->addMenu("Options");

    // Edit 
    editAction = new QAction("Edit", this);
    editAction->setCheckable(true);
    connect(editAction, &QAction::toggled, this, [=](bool on) {
        if (on) {
            view3DAction->setChecked(false);
            canvas->setMode(GLCanvas::EDIT);
        }
        else {
            canvas->setMode(GLCanvas::DRAW);
        }
        });
    optMenu->addAction(editAction);

    // Clear
    auto* clearAction = new QAction("Clear", this);
    connect(clearAction, &QAction::triggered, this, [=]() {
        canvas->clearCanvas();
        editAction->setChecked(false);
        view3DAction->setChecked(false);
        });
    optMenu->addAction(clearAction);

    // 3D View 
    view3DAction = new QAction("3D View", this);
    view3DAction->setCheckable(true);
    connect(view3DAction, &QAction::toggled, this, [=](bool on) {
        if (on) editAction->setChecked(false);
        canvas->toggle3DView();
        });
    optMenu->addAction(view3DAction);
}