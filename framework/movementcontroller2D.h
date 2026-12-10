/*
 * =====================================================================================
 *
 *       Filename:  movementcontroller2D.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/20/2010 03:07:00 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef MOVEMENT_CONTROLLER_2D
#define MOVEMENT_CONTROLLER_2D

#include<framework/types.h>
#include<math/include/matrix4.h>
#include <math/include/vector.h>

ALICE_BEGIN

/** \class Movement2D
    \brief Basic abstract class for 2 dimensinal objects.

    This is the basic for 2 dimensional objects. Every 2 dimensional movement
    controller needs to inherit this, then all objects can be cross casted to retrive
    the position matrix.

**/
class Movement2D{
    public:
        virtual void SetPosition(int x, int y) = 0;
        virtual void SetRotation(float rot) = 0;
        virtual void SetDepth(int d) = 0;
        virtual const Matrix4& GetPosition() const = 0;

        virtual void Update(float elapsed_time) = 0;

};

/** \class MovementBase2D

    The class contains methods to set the orientation, position and rotation
    for a 2 dimensional object. This movement controller is for non moving objects.

**/
class MovementBase2D : public Movement2D{
    public:
        MovementBase2D();
        virtual ~MovementBase2D();

        virtual void SetPosition(int x, int y);
        virtual void SetRotation(float rot);
        virtual void SetDepth(int d);
        virtual const Matrix4& GetPosition() const;
        virtual void Rotate(const Matrix4 &rot);
        virtual void RotateByDeg(float deg);
        virtual void MoveBy(float step);

        virtual void Update(float elapsed_time);

    protected:
        Matrix4 m_position;
        Vector3 m_forward;
        Vector3 m_direction;
};

class MovementController2D : public MovementBase2D{
    public:
        MovementController2D();
        virtual ~MovementController2D();

        void Forward(float speed);
        void Stop();
        void Reverse(float speed);
        void Rotate(float speed);
        void Rotate(const Matrix4 &m){ MovementBase2D::Rotate(m);}

        virtual void Update(float elapsed_time);

    protected:
        float m_maxSpeed;
        float m_maxRotSpeed;
        float m_speed;
        float m_rot;
};

ALICE_END
#endif

