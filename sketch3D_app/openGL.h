#pragma once

#include<QWindow>
#include<QOpenGLFunctions>

QT_FORWARD_DECLARE_CLASS(QPainter)
QT_FORWARD_DECLARE_CLASS(QOpenGLContext)
QT_FORWARD_DECLARE_CLASS(QOpenGLPaintDevice)

class openGLWindow : public QWindow, protected QOpenGLFunctions
{
	Q_OBJECT;

public:
	explicit openGLWindow(QWindow* parent = nullptr);
	~openGLWindow();

	virtual void render(QPainter* painter);
	virtual void render();

	virtual void initialize();

	void setAnimating(bool animating);

public slots:
	void renderLater();
	void renderNow();

protected:
	bool event(QEvent* event) override;

	void exposeEvent(QExposeEvent* event) override;

private:
	bool m_animating = false;

	QOpenGLContext* m_context = nullptr;//
	QOpenGLPaintDevice* m_device = nullptr;
};