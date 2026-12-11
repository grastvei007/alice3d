#include "renderwidget.h"

RenderWidget::RenderWidget(alice::RenderDevice &renderDevice, QWidget *parent)
    : renderDevice_(renderDevice),
    QOpenGLWidget(parent)
{}

void RenderWidget::initializeGL()
{

}

void RenderWidget::resizeGL(int w, int h)
{

}

void RenderWidget::paintGL()
{

}

void RenderWidget::keyPressEvent(QKeyEvent *event)
{

}

void RenderWidget::closeEvent(QCloseEvent *event)
{

}

