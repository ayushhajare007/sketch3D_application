#include "openGL.h"
#include "ShapeRender.h"
#include <QtWidgets/QApplication>
#include<QGuiApplication>
#include <QMouseEvent>
#include <QMainWindow>
#include <QToolBar>
#include <QLabel>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QSurfaceFormat format;
    format.setSamples(16);

    ShapeRender* window = new ShapeRender();
    window->setFormat(format);

    QWidget* container = QWidget::createWindowContainer(window);

    QMainWindow mainWindow;
    mainWindow.setCentralWidget(container);

    QToolBar* toolbar = mainWindow.addToolBar("Tools");
    QAction* square = toolbar->addAction("Square");
    QAction* rectangle = toolbar->addAction("Rectangle");
    QAction* circle = toolbar->addAction("Circle");
    QAction* view3D = toolbar->addAction("3D View");
    QAction* scale = toolbar->addAction("Scale");
    QAction* convert3D = toolbar->addAction("Convert to 3D");
    QAction* loadSTL = toolbar->addAction("loadSTL");

    QLabel* instructions = new QLabel("  Select a shape button to start drawing");
    toolbar->addSeparator();
    toolbar->addWidget(instructions);

    QObject::connect(square, &QAction::triggered, window, &ShapeRender::setDrawSquare);
    QObject::connect(rectangle, &QAction::triggered, window, &ShapeRender::setDrawRectangle);
    QObject::connect(circle, &QAction::triggered, window, &ShapeRender::setDrawCircle);
    QObject::connect(view3D, &QAction::triggered, window, &ShapeRender::toggleView3D);
    QObject::connect(scale, &QAction::triggered, window, &ShapeRender::setScale);
    QObject::connect(convert3D, &QAction::triggered, window, &ShapeRender::convertTo3D);
    QObject::connect(loadSTL, &QAction::triggered, window, &ShapeRender::loadSTLFiles);
    QObject::connect(window, &ShapeRender::instructionChanged, instructions, &QLabel::setText);

    mainWindow.resize(800, 800);
    mainWindow.show();

    //openGLWindow window;
    //window.show();
    return app.exec();
}



