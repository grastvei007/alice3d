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

#include "main.h"


class Player{// : public Object{
    public:
        Player();
        ~Player();

        void Update(float elapsed_time);
        void Draw();
        void SetRenderID(int id);
        int GetRenderID();
        const Vector3& GetPosition() const;
        const Matrix4& GetView() const;
        bool Collide(const Ray &ray, int *type);
        void DoCollide(int type);
        void Force(const Vector3 &force);
        void Fire();

        Ray GetRay() const;
        void SetPosition(const Vector3 &pos);

    protected:
        MovementController3D    *m_controller;
        Keyboard                *m_keyboard;
        GamePad                 *m_gamepad;
        float                   m_fireDelay;

};

#endif
