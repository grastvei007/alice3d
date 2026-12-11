/*
 * =====================================================================================
 *
 *       Filename:  camera.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/13/2009 08:27:46 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include <framework/camera.h>
#include <math/include/matrix4.h>

ALICE_BEGIN


Camera::Camera(Matrix4 &viewMatrix) :
    viewMatrix_(viewMatrix)
{

}

void Camera::setPosition(float x, float y, float z)
{
    pos_.Set(x, y, z);
}

void Camera::setPosition(const Vector3 &position)
{
    pos_ = position;
}

void Camera::setView(const Matrix4 &view)
{
    view_ = view;
}

const Matrix4 &Camera::rotation()
{
    return view_;
}

const Vector3 &Camera::position()
{
    return pos_;
}



ALICE_END

