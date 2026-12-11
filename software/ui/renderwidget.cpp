#include "renderwidget.h"
#include <QTimer>
#include <framework/camera.h>

RenderWidget::RenderWidget(alice::RenderDevice &renderDevice, QWidget *parent)
    : renderDevice_(renderDevice),
    QOpenGLWidget(parent)
{}

void RenderWidget::initializeGL()
{
    renderDevice_.SetMode(alice::ALICE_PERSPECTIVE, 0);
    resizeGL(width(), height());

    frameTimer_ = new QTimer(this);
    connect(frameTimer_, &QTimer::timeout, this, [this]{ update(); });
    frameTimer_->start(16);
}

void RenderWidget::resizeGL(int w, int h)
{
    // Qt equivalent of handling SDL_VIDEORESIZE: keep the render device
    // viewport in sync with the widget size.
    if(w <= 0 || h <= 0)
        return;

    renderDevice_.SetSize(w, h);

    alice::ALICE_VIEWPORT vp;
    vp.x      = 0;
    vp.y      = 0;
    vp.width  = w;
    vp.height = h;
    vp.minZ   = 0.1f;
    vp.maxZ   = 1000.0f;
    renderDevice_.SetViewPort(&vp, 0);
    renderDevice_.SetViewPort(0); // activates it -> glViewport(...)
}

void RenderWidget::paintGL()
{
    renderDevice_.renderFrame();

 /*   for(unsigned int i=0; i<objects.size(); i++){
        // std::cout << i << std::endl;
        m_renderdevice->PushMatrix();
        m_renderdevice->MultMatrix( objects[i]->GetPosition()  );
        //std::cout << objects[i]->GetPosition()  << std::endl;
        m_renderdevice->DrawObject( objects[i]->GetRenderID() );
        m_renderdevice->PopMatrix();
    }*/

}

void RenderWidget::keyPressEvent(QKeyEvent *event)
{

}

void RenderWidget::closeEvent(QCloseEvent *event)
{

}

