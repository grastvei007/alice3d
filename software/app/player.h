#ifndef PLAYER_H
#define PLAYER_H

#include <QObject>
#include <QTimer>
#include <X11/Xlib.h>
#include <X11/keysym.h>
#include <framework/camera.h>
#include <framework/movementcontroller.h>

class Player : public QObject
{
    Q_OBJECT
public:
    explicit Player(alice::Camera &camera, QObject *parent = nullptr);

signals:
protected slots:
    void keyPressListener();

protected:
    bool isKeyPressed(KeySym ks);

private:
    alice::Camera &camera_;
    alice::MovementController3D movementController_;
    QTimer *timer_;
    float updateTimerMs_ = 16.0;

};

#endif // PLAYER_H
