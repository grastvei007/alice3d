#include "player.h"
#include <iostream>

Player::Player(alice::Camera &camera, QObject *parent)
    : QObject{parent},
    camera_(camera)
{
    movementController_.SetPosition(0,280,500);
    movementController_.SetRotation(-1.57,0,0);
    movementController_.SetRotation(0,0,1.5);
    movementController_.SetMaxSpeed(1);
    movementController_.SetMaxRotation(0.005, 0.005, 0.005);

    timer_ = new QTimer(this);
    connect(timer_, &QTimer::timeout, this, [this]{keyPressListener();});
    timer_->start((int)updateTimerMs_);
}

void Player::keyPressListener()
{
    if(isKeyPressed(XK_f))
    {
       std::cout << "f is pressed" << std::endl;
    }

    if(isKeyPressed(XK_Up))
    {
        std::cout << "up is pressed" << std::endl;
        movementController_.SetSpeed(100);
    }
    else if(isKeyPressed(XK_Down))
    {
        movementController_.SetSpeed(-100);
    }
    else
    {
        movementController_.SetSpeed(0);
    }

    if(isKeyPressed(XK_Left))
    {
        movementController_.SetRotationSpeedZ( -32000 );
    }
    else if(isKeyPressed(XK_Right))
    {
        movementController_.SetRotationSpeedZ( 32000 );
    }
    else
    {
        movementController_.SetRotationSpeedZ( 0 );
    }

    movementController_.Update(updateTimerMs_);

    camera_.setView(movementController_.GetRotation());
    camera_.setPosition(movementController_.GetPos());
}

bool Player::isKeyPressed(KeySym ks)
{
    Display *dpy = XOpenDisplay(":0");
    char keys_return[32];
    XQueryKeymap(dpy, keys_return);
    KeyCode kc2 = XKeysymToKeycode(dpy, ks);
    bool isPressed = !!(keys_return[kc2 >> 3] & (1 << (kc2 & 7)));
    XCloseDisplay(dpy);
    return isPressed;
}

