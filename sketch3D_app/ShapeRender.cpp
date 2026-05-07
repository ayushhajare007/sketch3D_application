#include "ShapeRender.h"
#include "openGL.h"
#include "STLwrite.h"
#include "STLread.h"
#include <QDir>

#include <QMatrix4x4>
#include <QScreen>
#include <QtMath>
#include <cmath>
#include <algorithm>

static const char* vertexShaderSource = "attribute highp vec4 posAttr;\n"
"attribute lowp vec4 colAttr;\n"
"varying lowp vec4 col;\n"
"uniform highp mat4 matrix;\n"
"void main() {\n"
"   col = colAttr;\n"
"   gl_Position = matrix * posAttr;\n"
"}\n";

static const char* fragmentShaderSource = "varying lowp vec4 col;\n"
"void main() {\n"
"   gl_FragColor = col;\n"
"}\n";


void ShapeRender::initialize()
{
    m_vbo.create();
    m_vbo.bind();
    m_vbo.allocate(nullptr, 0);

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat), nullptr);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(GLfloat),
        reinterpret_cast<void*>(3 * sizeof(GLfloat)));

    m_program = new QOpenGLShaderProgram(this);
    m_program->addShaderFromSourceCode(QOpenGLShader::Vertex, vertexShaderSource);
    m_program->addShaderFromSourceCode(QOpenGLShader::Fragment, fragmentShaderSource);
    m_program->bindAttributeLocation("posAttr", 0);
    m_program->bindAttributeLocation("colAttr", 1);
    m_program->link();
    m_program->bind();

    m_matrixUniform = m_program->uniformLocation("matrix");
    Q_ASSERT(m_matrixUniform != -1);
}

void ShapeRender::buildVertices() {
    m_vertices.clear();

    for (const Shape& s : m_shape) {
        if (s.is3D) {
            if (s.type == ShapeType::Square)    addCubeVertices(s);
            if (s.type == ShapeType::Rectangle) addCuboidVertices(s);
            if (s.type == ShapeType::Circle)    addSphereVertices(s);
        }
        //else {
        //    if (s.type == ShapeType::Square || s.type == ShapeType::Rectangle) addQuadrilateralVertices(s);
        //    if (s.type == ShapeType::Circle)    addCircleVertices(s);
        //}
        else {
            m_vertices.insert(
                m_vertices.end(),
                s.mesh.begin(),
                s.mesh.end()
            );
        }

    }

    if (m_hasPreview) {
        m_vertices.insert(
            m_vertices.end(),
            m_previewShape.mesh.begin(),
            m_previewShape.mesh.end()
        );
    }
}

void ShapeRender::render() {
    const qreal retinaScale = devicePixelRatio();
    glViewport(0, 0, width() * retinaScale, height() * retinaScale);

    glClear(GL_COLOR_BUFFER_BIT);

    buildVertices();

    m_vbo.bind();
    m_vbo.allocate(m_vertices.data(), m_vertices.size() * sizeof(Vertex));

    m_program->bind();

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);

    QMatrix4x4 matrix;
    if (m_is3D) {
        glEnable(GL_DEPTH_TEST);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        matrix.perspective(60.0f, 4.0f / 3.0f, 0.1f, 100.0f);
        matrix.translate(0, 0, -1);
        matrix.rotate(100.0f * m_frame / screen()->refreshRate(), 0, 1, 0);
    }
    else {
        glDisable(GL_DEPTH_TEST);
    }

    m_program->setUniformValue(m_matrixUniform, matrix);


    glDrawArrays(GL_TRIANGLES, 0, m_vertices.size());

    glDisableVertexAttribArray(0);
    glDisableVertexAttribArray(1);

    m_program->release();

    ++m_frame;
}

void ShapeRender::mousePressEvent(QMouseEvent* event) {
    
    if (m_state == AppState::DrawSquare || m_state == AppState::DrawRectangle || m_state == AppState::DrawCircle) {
        float px = event->pos().x();
        float py = event->pos().y();

        // opengl coordinates (-1 to 1)
        float cx = (2.0f / width()) * px - 1.0f;
        float cy = -(2.0f / height()) * py + 1.0f;

        m_dragStartX = cx;  // store drag start here
        m_dragStartY = cy;

        m_isDragging = true;
    }
    else {
        float cx = (2.0f / width()) * event->pos().x() - 1.0f;
        float cy = -(2.0f / height()) * event->pos().y() + 1.0f;

        // already selected check corners for scaling
        if (m_selectedShape != -1) {
            Shape& s = m_shape[m_selectedShape];
            std::vector<std::pair<float, float>> corners;
            
            // making corner data
            if (s.type == ShapeType::Circle) {
                corners = { {s.x + s.width, s.y}, {s.x - s.width, s.y},
                           {s.x, s.y + s.width}, {s.x, s.y - s.width} };
            }
            else {
                corners = { {s.x, s.y}, {s.x + s.width, s.y},
                           {s.x, s.y - s.height}, {s.x + s.width, s.y - s.height} };
            }

            // which corner is selected for scaling
            for (int c = 0; c < 4; c++) {
                float dist = sqrt((cx - corners[c].first) * (cx - corners[c].first) + (cy - corners[c].second) * (cy - corners[c].second));
                if (dist < 0.05f) {
                    m_selectedCorner = c;
                    m_isDragging = true;
                    m_dragStartX = cx;
                    m_dragStartY = cy;
                    return; // corner found, skip selection
                }
            }
        }

        // deselect previous
        if (m_selectedShape != -1) {
            m_shape[m_selectedShape].selected = false;

            if (m_shape[m_selectedShape].type == ShapeType::Circle)
                addCircleVertices(m_shape[m_selectedShape]);
            else
                addQuadrilateralVertices(m_shape[m_selectedShape]);

            m_selectedShape = -1;
        }

        // selection of 2d shapes. set selected value to true for only one shape of all the shapes 
        bool found = false;
        for (int i = 0; i < m_shape.size(); i++) {
            if (m_shape[i].type == ShapeType::Circle) {
                float dist = sqrt((cx - m_shape[i].x) * (cx - m_shape[i].x) + (cy - m_shape[i].y) * (cy - m_shape[i].y));
                if (dist <= m_shape[i].width) {
                    m_selectedShape = i;
                    m_shape[i].selected = true;
                    addCircleVertices(m_shape[i]);
                    
                    found = true;
                    break;
                }
            }
            else {
                if (cx >= m_shape[i].x && cx <= m_shape[i].x + m_shape[i].width &&
                    cy <= m_shape[i].y && cy >= m_shape[i].y - m_shape[i].height) {
                    m_selectedShape = i;
                    m_shape[i].selected = true;
                    addQuadrilateralVertices(m_shape[i]);
                    found = true;
                    break;
                }
            }
        }
        if (!found) {
            for (int i = 0; i < m_shape.size(); i++) {
                m_shape[i].selected = false;

                if (m_shape[i].type == ShapeType::Circle)
                    addCircleVertices(m_shape[i]);
                else
                    addQuadrilateralVertices(m_shape[i]);
            }
            m_selectedShape = -1;
        }
        renderNow();
    }
}

void ShapeRender::mouseMoveEvent(QMouseEvent* event) {
    float cx = (2.0f / width()) * event->pos().x() - 1.0f;
    float cy = -(2.0f / height()) * event->pos().y() + 1.0f;

    if (!m_isDragging) return;

    // Scaling logic for 2d shapes
    if (m_state == AppState::Scale && m_selectedShape != -1) {
        Shape& s = m_shape[m_selectedShape];
        float dx = cx - m_dragStartX;
        float dy = cy - m_dragStartY;

        if (s.type == ShapeType::Circle) {
            s.width += abs(dx) > abs(dy) ? dx : dy;
            addCircleVertices(s);
        }
        else if (s.type == ShapeType::Rectangle) {
            if (m_selectedCorner == 1 || m_selectedCorner == 3) s.width += dx;
            if (m_selectedCorner == 0 || m_selectedCorner == 2) { s.x += dx; s.width -= dx; }
            if (m_selectedCorner == 2 || m_selectedCorner == 3) s.height -= dy;
            if (m_selectedCorner == 0 || m_selectedCorner == 1) { s.y += dy; s.height += dy; }
            addQuadrilateralVertices(s); 
        }
        else if (s.type == ShapeType::Square) {
            if (m_selectedCorner == 1 || m_selectedCorner == 3) s.width += dx;
            if (m_selectedCorner == 0 || m_selectedCorner == 2) { s.x += dx; s.width -= dx; }
            if (m_selectedCorner == 2 || m_selectedCorner == 3) s.height -= dy;
            if (m_selectedCorner == 0 || m_selectedCorner == 1) { s.y += dy; s.height += dy; }
            s.height = s.width;
            addQuadrilateralVertices(s);
        }
        m_dragStartX = cx;
        m_dragStartY = cy;
        renderNow();
        return;
    }

    // Draw 2d shapes
    Shape s;
    if (m_state == AppState::DrawSquare) {
        s.type = ShapeType::Square;
        s.width = abs(m_dragStartX - cx);
        s.height = s.width;
        s.x = std::min(m_dragStartX, cx);
        s.y = std::max(m_dragStartY, cy);
    }
    else if (m_state == AppState::DrawRectangle) {
        s.type = ShapeType::Rectangle;
        s.width = abs(m_dragStartX - cx);
        s.height = abs(m_dragStartY - cy);
        s.x = std::min(m_dragStartX, cx);
        s.y = std::max(m_dragStartY, cy);
    }
    else {
        s.type = ShapeType::Circle;
        s.x = (m_dragStartX + cx) / 2.0f;
        s.y = (m_dragStartY + cy) / 2.0f;
        s.width = abs(m_dragStartX - cx) / 2.0f;
        s.height = 0.0f;
    }

    s.selected = false;
    s.is3D = false;

    if (s.type == ShapeType::Circle)
        addCircleVertices(s);
    else
        addQuadrilateralVertices(s);

    m_previewShape = s;
    m_hasPreview = true;
    renderNow();
}

void ShapeRender::mouseReleaseEvent(QMouseEvent* event) {
    STLwrite writer;

    if (m_state == AppState::Scale && m_selectedShape != -1) {
        Shape& s = m_shape[m_selectedShape];
        if (s.fileName.empty()) {
            // first time → create file
            if (s.type == ShapeType::Circle)
                s.fileName = writer.writeCircle(s);
            else
                s.fileName = writer.writeQuad(s);
        }
        else {
            // already has file → overwrite
            if (s.type == ShapeType::Circle)
                writer.writeCircle(s, s.fileName);
            else
                writer.writeQuad(s, s.fileName);
        }
    }

    if(m_hasPreview){

        Shape newShape = m_previewShape;
        // write stl file for 2d shapes
        if (newShape.type == ShapeType::Square ||
            newShape.type == ShapeType::Rectangle) {
            newShape.fileName = writer.writeQuad(newShape);
        }
        else if (m_previewShape.type == ShapeType::Circle) {
            newShape.fileName = writer.writeCircle(newShape);
        }

        // reading stl file is retriving the vertex data
        //newShape.mesh = STLread::load(newShape.fileName);
        if (newShape.type == ShapeType::Circle)
            addCircleVertices(newShape);
        else
            addQuadrilateralVertices(newShape);

        m_shape.push_back(newShape);
    }

    m_isDragging = false;
    m_hasPreview = false;
    m_selectedCorner = -1;
    renderNow();
}

void ShapeRender::setDrawSquare() {
    m_state = AppState::DrawSquare;
    emit instructionChanged("  Draw Square: Click and drag on canvas");
}
void ShapeRender::setDrawRectangle() {
    m_state = AppState::DrawRectangle;
    emit instructionChanged("  Draw Rectangle: Click and drag on canvas");
}
void ShapeRender::setDrawCircle() {
    m_state = AppState::DrawCircle;
    emit instructionChanged("  Draw Circle: Click and drag on canvas");
}

void ShapeRender::toggleView3D() {
    m_is3D = !m_is3D;
    setAnimating(m_is3D);
    emit instructionChanged("  3D View: Canvas rotating in 3D, click again to return");
}

void ShapeRender::setScale() {
    m_state = AppState::Scale;
    emit instructionChanged("  Scale: Click shape to select, then drag corners");
}

void ShapeRender::addQuadrilateralVertices(Shape& s) {
    s.mesh.clear();
    
    float x = s.x;
    float y = s.y;
    float w = s.width;
    float h = s.height;

    float r = s.selected ? 0.0f : 1.0f;
    float g = 0.0f;
    float b = s.selected ? 1.0f : 0.0f;

    // triangle 1
    s.mesh.push_back({ x, y, 0, r, g, b });
    s.mesh.push_back({ x + w, y, 0, r, g, b });
    s.mesh.push_back({ x, y - h, 0, r, g, b });

    // triangle 2
    s.mesh.push_back({ x + w, y - h, 0, r, g, b });
    s.mesh.push_back({ x + w, y, 0, r, g, b });
    s.mesh.push_back({ x, y - h, 0, r, g, b });
}
void ShapeRender::addCircleVertices(Shape& s) {
    s.mesh.clear();
    
    float cx = s.x;      // centre x
    float cy = s.y;      // centre y
    float ra = s.width;   // radius

    int numSlices = 36;
    float step = 2.0f * M_PI / numSlices;
    float r = 0.0f;
    float g =  s.selected ? 0.0f : 1.0f;
    float b = s.selected ? 1.0f : 0.0f;

    for (int i = 0; i < numSlices; i++) {
        float a1 = i * step;
        float a2 = (i + 1) * step;

        // vertex 1: centre
        s.mesh.push_back({ cx, cy, 0, r, g, b });

        // vertex 2: edge at angle a1
        s.mesh.push_back({cx + ra * cos(a1), cy + ra * sin(a1), 0, r,g,b});

        // vertex 3: edge at angle a2
        s.mesh.push_back({cx + ra * cos(a2),cy + ra * sin(a2), 0, r,g,b});
    }
}


void ShapeRender::convertTo3D() {
    if (m_selectedShape == -1) {
        emit instructionChanged("  Convert to 3D: Select a shape first using Scale mode!");
        return;
    }

    Shape& s = m_shape[m_selectedShape];
    s.is3D = true;
    

    STLwrite writer;
    if (s.fileName.find("_3D") == std::string::npos) {
        std::string oldFile = s.fileName;
        std::string newName = s.fileName;

        size_t pos = newName.find(".stl");
        if (pos != std::string::npos)
            newName.insert(pos, "_3D");
        else
            newName += "_3D.stl";

        std::remove(oldFile.c_str());
        
        s.fileName = newName;
    }
    
    if (s.type == ShapeType::Square) {
        writer.writeCube(s, s.fileName);
    }
    else if (s.type == ShapeType::Rectangle) {
        writer.writeCuboid(s, s.fileName);
    }
    else if (s.type == ShapeType::Circle) {
        writer.writeSphere(s, s.fileName);
    }

    m_is3D = true;
    setAnimating(true);

    emit instructionChanged("  Shape converted to 3D!");
    renderNow();
}

void ShapeRender::addCubeVertices(const Shape& s) {
    float x = s.x, y = s.y, w = s.width, h = s.width, d = s.width;

    auto face = [&](float x1, float y1, float z1, float x2, float y2, float z2,
        float x3, float y3, float z3, float x4, float y4, float z4,
        float r, float g, float b) {
            m_vertices.push_back({ x1,y1,z1,r,g,b });
            m_vertices.push_back({ x2,y2,z2,r,g,b });
            m_vertices.push_back({ x3,y3,z3,r,g,b });
            m_vertices.push_back({ x2,y2,z2,r,g,b });
            m_vertices.push_back({ x3,y3,z3,r,g,b });
            m_vertices.push_back({ x4,y4,z4,r,g,b });
        };

    // front
    face(x, y, 0, x + w, y, 0, x, y - h, 0, x + w, y - h, 0, 1, 0, 0);
    // back
    face(x, y, -d, x + w, y, -d, x, y - h, -d, x + w, y - h, -d, 0, 1, 0);
    // left
    face(x, y, 0, x, y, -d, x, y - h, 0, x, y - h, -d, 0, 0, 1);
    // right
    face(x + w, y, 0, x + w, y, -d, x + w, y - h, 0, x + w, y - h, -d, 1, 1, 0);
    // top
    face(x, y, 0, x + w, y, 0, x, y, -d, x + w, y, -d, 0, 1, 1);
    // bottom
    face(x, y - h, 0, x + w, y - h, 0, x, y - h, -d, x + w, y - h, -d, 1, 0, 1);
}

void ShapeRender::addCuboidVertices(const Shape& s) {
    float x = s.x, y = s.y, w = s.width, h = s.height, d = s.width;

    auto face = [&](float x1, float y1, float z1, float x2, float y2, float z2,
        float x3, float y3, float z3, float x4, float y4, float z4,
        float r, float g, float b) {
            m_vertices.push_back({ x1,y1,z1,r,g,b });
            m_vertices.push_back({ x2,y2,z2,r,g,b });
            m_vertices.push_back({ x3,y3,z3,r,g,b });
            m_vertices.push_back({ x2,y2,z2,r,g,b });
            m_vertices.push_back({ x3,y3,z3,r,g,b });
            m_vertices.push_back({ x4,y4,z4,r,g,b });
        };

    face(x, y, 0, x + w, y, 0, x, y - h, 0, x + w, y - h, 0, 1, 0, 0);
    face(x, y, -d, x + w, y, -d, x, y - h, -d, x + w, y - h, -d, 0, 1, 0);
    face(x, y, 0, x, y, -d, x, y - h, 0, x, y - h, -d, 0, 0, 1);
    face(x + w, y, 0, x + w, y, -d, x + w, y - h, 0, x + w, y - h, -d, 1, 1, 0);
    face(x, y, 0, x + w, y, 0, x, y, -d, x + w, y, -d, 0, 1, 1);
    face(x, y - h, 0, x + w, y - h, 0, x, y - h, -d, x + w, y - h, -d, 1, 0, 1);
}

void ShapeRender::addSphereVertices(const Shape& s) {
    float cx = s.x, cy = s.y, r = s.width;
    int slices = 36, stacks = 18;

    for (int i = 0; i < stacks; i++) {
        float phi1 = M_PI * (-0.5f + (float)i / stacks);
        float phi2 = M_PI * (-0.5f + (float)(i + 1) / stacks);

        for (int j = 0; j < slices; j++) {
            float theta1 = 2.0f * M_PI * (float)j / slices;
            float theta2 = 2.0f * M_PI * (float)(j + 1) / slices;

            float x1 = cx + r * cos(phi1) * cos(theta1);
            float y1 = cy + r * cos(phi1) * sin(theta1);
            float z1 = r * sin(phi1);

            float x2 = cx + r * cos(phi1) * cos(theta2);
            float y2 = cy + r * cos(phi1) * sin(theta2);
            float z2 = r * sin(phi1);

            float x3 = cx + r * cos(phi2) * cos(theta1);
            float y3 = cy + r * cos(phi2) * sin(theta1);
            float z3 = r * sin(phi2);

            float x4 = cx + r * cos(phi2) * cos(theta2);
            float y4 = cy + r * cos(phi2) * sin(theta2);
            float z4 = r * sin(phi2);

            m_vertices.push_back({ x1,y1,z1, 1,0,0 });
            m_vertices.push_back({ x2,y2,z2, 0,1,0 });
            m_vertices.push_back({ x3,y3,z3, 0,0,1 });
            m_vertices.push_back({ x2,y2,z2, 0,1,0 });
            m_vertices.push_back({ x3,y3,z3, 0,0,1 });
            m_vertices.push_back({ x4,y4,z4, 1,1,0 });
        }
    }
}

void ShapeRender::loadSTLFiles()
{
    QDir dir(".");
    QStringList files = dir.entryList(QStringList() << "*.stl", QDir::Files);

    for (const QString& file : files) {

        Shape s;
        s.fileName = file.toStdString();
        s.mesh = STLread::load(s.fileName);

        s.selected = false;
        s.is3D = false;

        m_shape.push_back(s);
    }
    renderNow();
}