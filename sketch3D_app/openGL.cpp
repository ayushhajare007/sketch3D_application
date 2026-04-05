#include "openGL.h"

#include<QPainter>
#include<QOpenGLContext>
#include<QOpenGLPaintDevice>


// constructor: 
openGLWindow::openGLWindow(QWindow* parent)
	: QWindow(parent)
{
	setSurfaceType(QWindow::OpenGLSurface);
}

openGLWindow::~openGLWindow()
{
	delete m_device;
}

void openGLWindow::render(QPainter* painter)
{
	Q_UNUSED(painter);
}

void openGLWindow::initialize()
{

}

void openGLWindow::render()
{
	if (!m_device)
		m_device = new QOpenGLPaintDevice;

	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

	m_device->setSize(size() * devicePixelRatio());
	m_device->setDevicePixelRatio(devicePixelRatio());

	QPainter painter(m_device);
	render(&painter);
}

void openGLWindow::renderLater()
{
	requestUpdate();
}

bool openGLWindow::event(QEvent* event)
{
	switch (event->type()) {
	case QEvent::UpdateRequest:
		renderNow();
		return true;
	default:
		return QWindow::event(event);
	}
}

void openGLWindow::exposeEvent(QExposeEvent* event)
{
	Q_UNUSED(event);

	if (isExposed())
		renderNow();
}

void openGLWindow::renderNow()
{
	if (!isExposed())
		return;

	bool needsInitialize = false;

	if (!m_context) {
		m_context = new QOpenGLContext(this);
		m_context->setFormat(requestedFormat());
		m_context->create();

		needsInitialize = true;
	}

	m_context->makeCurrent(this);

	if (needsInitialize) {
		initializeOpenGLFunctions();
		initialize();
	}

	render();

	m_context->swapBuffers(this);

	if (m_animating)
		renderLater();

}

void openGLWindow::setAnimating(bool animating)
{
	m_animating = animating;

	if (animating)
		renderLater();
}

