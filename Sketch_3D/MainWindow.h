#pragma once
#include <QMainWindow>
#include <QAction>

class GLCanvas;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow();

private:
    GLCanvas* canvas;
    QAction* editAction;
    QAction* view3DAction;
};