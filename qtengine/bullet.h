/*
 * =====================================================================================
 *
 *       Filename:  bullet.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  02/13/2011 02:13:30 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */
#ifndef BULLET_H
#define BULLET_H

#include <framework/cube.h>


class Bullet : public alice::Cube{
    public:
        Bullet();
        ~Bullet();
        Bullet(const Bullet &bullet);

        bool Collide(ObjectScene *obj, int *type);
        void DoCollide(int type);

    protected :

};

#endif
