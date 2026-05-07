#pragma once
#include "openGL.h"
#include "Shape.h"

#include <QOpenGLShaderProgram>
#include <QOpenGLBuffer>
#include <QMouseEvent>
#include <vector>

class ShapeRender : public openGLWindow
{
    Q_OBJECT;

    public: 
	    using openGLWindow::openGLWindow;
        void initialize() override;
        void render() override;

        void mousePressEvent(QMouseEvent* event) override;
        void mouseMoveEvent(QMouseEvent* event) override;
        void mouseReleaseEvent(QMouseEvent* event) override;
        void buildVertices();

        void addQuadrilateralVertices(Shape& s);
        void addCircleVertices(Shape& s);

        void addCubeVertices(const Shape& s);
        void addCuboidVertices(const Shape& s);
        void addSphereVertices(const Shape& s);

    public slots:
        void setDrawSquare();
        void setDrawRectangle();
        void setDrawCircle();
        void setScale();
        void toggleView3D();
        void convertTo3D();
        void loadSTLFiles();

    private:
        GLint m_matrixUniform = 0;
        QOpenGLBuffer m_vbo;
        QOpenGLShaderProgram* m_program = nullptr;
        int m_frame = 0;


        bool m_isDragging = false;
        
        bool m_is3D = false;
        
        float m_dragStartX = 0.0f;
        float m_dragStartY = 0.0f;

        float m_currentX = 0.0f;
        float m_currentY = 0.0f;
                
        AppState m_state = AppState::DrawSquare;

        int m_selectedShape = -1;
        int m_selectedCorner = -1;

        Shape m_previewShape;
        bool m_hasPreview = false;

        std::vector<Shape> m_shape;
        std::vector<Vertex> m_vertices;

   signals:
       void instructionChanged(const QString& text);
};

