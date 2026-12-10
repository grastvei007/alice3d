/*
 * =====================================================================================
 *
 *       Filename:  camera_third_person.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/14/2009 12:01:12 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include <framework/camera.h>
#include <math/include/quaternion.h>


ALICE_BEGIN

/*CameraThirdPerson::CameraThirdPerson() : Camera() , m_refPoint(){
    m_distance = 30;
    m_alpha = 0;
    m_beta = 0;
}

CameraThirdPerson::~CameraThirdPerson(){

}

void CameraThirdPerson::SetDistance(float d){
    m_distance = d;
}

void CameraThirdPerson::SetReferecePoint(float x, float y, float z){
    m_refPoint.Set(x,y,z);
}

void CameraThirdPerson::SetAngles(float a, float b){
    m_alpha = a;
    m_beta = b;
}


void CameraThirdPerson::Update(float et){
    Quaternion qframe;
    qframe.MakeFromEuler(m_alpha, m_beta, 0.0); // build rotation.
    Matrix4 rot;
    qframe.GetRotationMatrix(&rot);
    // calculate camera position.
    Vector3 cameraDirection = rot * m_initDirection;
    cameraDirection *= m_distance;
    Vector3 camPos(0,0,0); // test
    camPos += cameraDirection;

    // calculate view matrix.

}*/

ALICE_END
