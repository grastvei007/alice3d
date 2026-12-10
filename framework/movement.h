#ifndef MOVEMENT_H
#define MOVEMENT_H

#include<framework/types.h>

#include<math/include/matrix4.h>
#include<math/include/vector.h>


ALICE_BEGIN

/** \brief Holds the basic information for position and movement of an object.

**/
class Movement{
    public:
        Movement();
        virtual ~Movement();

        virtual void SetPosition( const Vector3 &pos);
        virtual void SetRotation( const Vector3 &rot) = 0;


        virtual void UpdatePosition(float elapsed_time) = 0;
        virtual const Matrix4& GetPosition() = 0;
        virtual void RecalculateAxis() = 0;

    protected:
        Matrix4 m_mtxPosition;


    // Maximum values.
        float       m_maxYawSpeed;
        float       m_maxRollSpeed;
        float       m_maxPitchSpeed;

        float       m_yawSpeed;
        float       m_rollSpeed;
        float       m_pitchSpeed;

        float       m_maxVelocity;
};


ALICE_END

#endif
