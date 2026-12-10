/*
 * =====================================================================================
 *
 *       Filename:  movementcontroller.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  01/11/2011 08:22:30 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef MOVEMENTCONTROLLER_H
#define MOVEMENTCONTROLLER_H

#include <framework/types.h>
#include <math/include/matrix4.h>
#include <math/include/vector.h>
#include <math/include/ray.h>
#include <math/include/quaternion.h>

ALICE_BEGIN

/** \class Movement3D
    \brief Abstract interface for all 3 dimensional objects.

**/

class Movement3D{
    public:
        virtual void SetPosition(float x, float y, float z) = 0;
        virtual void SetPosition(const Vector3 &pos) = 0;
        virtual void SetRotation(float x, float y, float z) = 0;
        virtual void SetRotation(const Vector3 &rot) = 0;
        virtual void SetRotation(const Matrix4 &rot) = 0;
        virtual const Matrix4& GetPosition() = 0;
        virtual void AddForce(const Vector3 &force) = 0;
        virtual Matrix4 GetView() const = 0;
        virtual const Matrix4& GetRotation() const = 0;
        virtual const Vector3& GetPos() const = 0;

        virtual void Update(float et) = 0;
};

/** \class MovementBase3D
    \brief Basic controller for none moving objects.

    With this movement controller the position and orientation
    for an object can be set.


**/

class MovementBase3D : public Movement3D{
    public:
        MovementBase3D();
        MovementBase3D(const MovementBase3D &m);
        virtual ~MovementBase3D();

        virtual void SetPosition(float x, float y, float z);
        virtual void SetPosition(const Vector3 &pos);
        virtual void SetRotation(float x, float y, float z);
        virtual void SetRotation(const Vector3 &rot);
        void SetRotation(const Matrix4 &rot);
        virtual const Matrix4& GetPosition();
        virtual Matrix4 GetView() const;
        virtual const Matrix4& GetRotation() const;
        virtual const Vector3& GetPos() const;

        virtual void Update(float et);
        virtual void AddForce(const Vector3 &force);

    protected:
        Matrix4 m_position;
        Vector3 m_force;

        Quaternion  m_rotation;
        Matrix4     m_view;
        Vector3     m_pos;
        Vector3     m_direction;
        Vector3     m_lookat;
};


/** \brief Movement controller for objects that can move in a 3-Dimensional space.

**/
class MovementController3D : public MovementBase3D{
    public:
        MovementController3D();
        MovementController3D( const MovementController3D &mv);
        virtual ~MovementController3D();

        void SetMaxRotationX(float x);
        void SetMaxRotationY(float y);
        void SetMaxRotationZ(float z);
        void SetMaxRotation(float x, float y, float z);
        void SetMaxSpeed(float s);
        Ray GetRay() const;

        virtual void SetRotationSpeedX(float x);
        virtual void SetRotationSpeedY(float y);
        virtual void SetRotationSpeedZ(float z);
        virtual void SetRotationSpeed(float x, float y, float z);
        virtual void SetSpeed(float s);


        virtual void Update(float et);
    protected:
        float m_maxRotSpeedX;
        float m_maxRotSpeedY;
        float m_maxRotSpeedZ;
        float m_rotX;
        float m_rotY;
        float m_rotZ;
        float m_maxSpeed;
        float m_speed;




};


class MovementController3DXbox : public MovementController3D{
    public:
        MovementController3DXbox();
        ~MovementController3DXbox();

        void SetRotationSpeedX(float x);
        void SetRotationSpeedY(float y);
        void SetRotationSpeedZ(float z);
        void SetRotationSpeed(float x, float y, float z);
        void SetSpeed(float s);

        //Matrix4& GetRotation() const;
        //Vector3& GetPos() const;

        void Update(float et);

    private:
        int m_sensitivity;
        // test.


};


ALICE_END

#endif

