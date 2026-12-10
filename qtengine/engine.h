#ifndef ENGINE_H
#define ENGINE_H
#include <QOpenGLWidget>
#include <QTimer>

#include "player.h"
#include <renderdevice/RenderDevice.hpp>
#include <framework/bsp.h>
#include <io/Keyboard.h>

namespace alice::engine{

class Engine : public QOpenGLWidget
{
    Q_OBJECT
public:
    explicit Engine(QWidget *parent = nullptr);

protected:
    void initializeGL() override;
    void resizeGL(int w, int h) override;
    void paintGL() override;
    void keyPressEvent(QKeyEvent *event) override;
    void closeEvent(QCloseEvent *event) override;

private:
    void load();

    bool                        m_running;
    QTimer                     *m_frameTimer = nullptr; // replaces the SDL main loop
    Player                      m_player;
    //MovementController3DXbox    *m_controller;
    RenderDevice                *m_renderdevice = nullptr;
    Keyboard                    *m_keyboard = nullptr;
    Bsp                         m_bsp;
};

}
#endif // ENGINE_H
