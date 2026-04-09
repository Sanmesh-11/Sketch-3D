#include "MainWindow.h"
#include "GLCanvas.h"
#include <QMenuBar>
#include <QAction>
#include <QFileDialog>
#include <QMessageBox>
#include <QFileInfo>

MainWindow::MainWindow()
{
    canvas = new GLCanvas(this);
    setCentralWidget(canvas);
    resize(900, 700);
    setWindowTitle("Sketch 3D");

    auto* drawMenu = menuBar()->addMenu("Draw");

    auto resetToggles = [&]() {
        editAction->setChecked(false);
        view3DAction->setChecked(false);
        };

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


    auto* stlMenu = menuBar()->addMenu("STL");

    // Export STL — triangulate current drawn shape → ASCII STL file
    auto* exportAction = new QAction("Export STL", this);
    connect(exportAction, &QAction::triggered, this, [=]() {
        if (!canvas->hasShape()) {
            QMessageBox::warning(this, "Export STL",
                "Draw a shape first, then switch to 3D View before exporting.");
            return;
        }

        QString path = QFileDialog::getSaveFileName(
            this, "Export STL", "model.stl", "STL Files (*.stl)");
        if (path.isEmpty()) return;

        if (!path.endsWith(".stl", Qt::CaseInsensitive))
            path += ".stl";

        if (canvas->exportSTL(path)) {
            QMessageBox::information(this, "Export STL",
                "Saved: " + QFileInfo(path).fileName());
        }
        else {
            QMessageBox::critical(this, "Export STL",
                "Failed to write STL file.\n"
                "Make sure you have drawn a shape (not a loaded STL).");
        }
        });
    stlMenu->addAction(exportAction);

    // Load STL — parse ASCII STL file and display it in 3D
    auto* loadAction = new QAction("Load STL", this);
    connect(loadAction, &QAction::triggered, this, [=]() {
        QString path = QFileDialog::getOpenFileName(
            this, "Load STL", "", "STL Files (*.stl)");
        if (path.isEmpty()) return;

        editAction->setChecked(false);
        view3DAction->setChecked(false);

        if (canvas->loadSTL(path)) {
            view3DAction->setChecked(true);    // reflect that 3D is now active
            QMessageBox::information(this, "Load STL",
                "Loaded: " + QFileInfo(path).fileName());
        }
        else {
            QMessageBox::critical(this, "Load STL",
                "Failed to load STL file.\n"
                "Only ASCII STL files are supported.");
        }
        });
    stlMenu->addAction(loadAction);
}