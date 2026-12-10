/*
 * =====================================================================================
 *
 *       Filename:  player.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  01/18/2011 05:15:34 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#ifndef PLAYER_H
#define PLAYER_H

#include <math/include/vector.h>
#include <math/include/matrix.h>
#include <math/include/ray.h>
#include <framework/movementcontroller.h>
#include <io/Keyboard.h>
#include <io/GamePad.h>

class Player{// : public Object{
    public:
        Player();
        ~Player();

        void Update(float elapsed_time);
        void Draw();
        void SetRenderID(int id);
        int GetRenderID();
        const alice::Vector3& GetPosition() const;
        const alice::Matrix4& GetView() const;
        bool Collide(const alice::Ray &ray, int *type);
        void DoCollide(int type);
        void Force(const alice::Vector3 &force);
        void Fire();

        alice::Ray GetRay() const;
        void SetPosition(const alice::Vector3 &pos);

    protected:
        alice::MovementController3D    *m_controller;
        alice::Keyboard                *m_keyboard;
        alice::GamePad                 *m_gamepad;
        float                   m_fireDelay;

};

#endif
