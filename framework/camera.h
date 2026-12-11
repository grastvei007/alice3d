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
#include <math/include/quaternion.h>

ALICE_BEGIN

class Camera
{
public:
    Camera(Matrix4 &viewMatrix);

    void setPosition(float x, float y, float z);
    void setPosition(const Vector3 &position);
    void setView(const Matrix4 &view);

    const Matrix4 &rotation();
    const Vector3 &position();

private:
    Matrix4 &viewMatrix_;

    Matrix4 position_;
    Matrix4 view_;
    Quaternion rotation_;
    Vector3 pos_;
};


ALICE_END

#endif


