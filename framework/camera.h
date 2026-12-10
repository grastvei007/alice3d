/*
 * =====================================================================================
 *
 *       Filename:  camera.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/13/2009 08:28:09 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef CAMERA_H
#define CAMERA_H

#include <framework/types.h>
#include <framework/movement.h>

ALICE_BEGIN

/*
class Camera : public Movement{
    public:

    protected:
};*/



/*
class Camera{
    public:
        Camera();
        virtual ~Camera();
        virtual void Update(float elapsed_time);
        virtual void RecalculateAxis();

    protected:
        Matrix4 m_view;
        Vector3 m_initDirection;
        Vector3 m_right;
        Vector3 m_forward;

        float m_forwardSpeed;
        float m_rotX, m_rotY, m_rotZ;
        int m_thrust;
        int m_slide;
        float m_maxforwardspeed;
        float m_maxslidespeed;


};


class CameraThirdPerson : public Camera{
    public:
        CameraThirdPerson();
        virtual ~CameraThirdPerson();
        void SetDistance(float dist);
        void SetReferecePoint(float x, float y, float z);
        void SetAngles(float alpha, float beta);

        void Update(float et);

    protected:
        Point m_refPoint; // point the camera looks at.
        float m_distance; // distance to target.
        float m_alpha; // angle x-axis
        float m_beta; // angle y-axis


};
*/
ALICE_END

#endif


