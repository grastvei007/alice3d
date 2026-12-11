#ifndef RENDERWIDGET_H
#define RENDERWIDGET_H

#include <QOpenGLWidget>
#include <renderdevice/RenderDevice.hpp>
#include <framework/bsp.h>
#include <io/Keyboard.h>

namespace alice{
class RenderDevice;
}

class RenderWidget : public QOpenGLWidget
{
    Q_OBJECT
public:
    explicit RenderWidget(alice::RenderDevice &renderDevice, QWidget *parent = nullptr);

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
    void keyPressEvent(QKeyEvent *event) override;
    void closeEvent(QCloseEvent *event) override;

private:
    void load();

    alice::RenderDevice &renderDevice_;

    bool                        m_running;
    QTimer                     *m_frameTimer = nullptr; // replaces the SDL main loop
 //   Player                      m_player;
   // alice::RenderDevice                *m_renderdevice = nullptr;
//    Keyboard                    *m_keyboard = nullptr;
//    Bsp
};

#endif // RENDERWIDGET_H
