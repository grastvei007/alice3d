/*
 * =====================================================================================
 *
 *       Filename:  movementcontroller2D.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/20/2010 03:07:28 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */
#include <framework/movementcontroller2D.h>
#include <math/include/vector.h>
#include <math/include/quaternion.h>
#include <iostream>

ALICE_BEGIN

MovementBase2D::MovementBase2D() :
    m_position(),
    m_forward(1,0,0)
{
    SetDepth(0);
}
MovementBase2D::~MovementBase2D(){

}

void MovementBase2D::SetPosition(int x, int y){
    m_position.Set(_41, x);
    m_position.Set(_42, y);

}
void MovementBase2D::SetRotation(float rot){
    Matrix4 t = m_position.GetTranslateMatrix();
    Matrix4 r;
    Quaternion q;
    q.MakeFromEuler(0.0, 0.0, rot);
    q.GetRotationMatrix(&r);
    m_position = t * r;

}

void MovementBase2D::Rotate(const Matrix4 &rot){
    Matrix4 t = m_position.GetTranslateMatrix();
    Matrix4 r = m_position.GetRotationMatrix();
    r *= rot;
    m_position =  t * r;
}

void MovementBase2D::RotateByDeg(float deg){
    Matrix4 t = m_position.GetTranslateMatrix();
    Matrix4 r = m_position.GetRotationMatrix();
    Matrix4 rot;
    Quaternion q;
    q.MakeFromEuler(0.0, 0.0, deg);
    q.GetRotationMatrix(&rot);
   // std::cout << "rot" << std::endl << rot << std::endl;
    r *= rot;
   // m_direction =  r * m_forward;
   // m_direction.Normalize();
    m_position = t * r;

}

void MovementBase2D::MoveBy(float step){
    Matrix4 t = m_position.GetTranslateMatrix();
    Matrix4 r = m_position.GetRotationMatrix();
    Vector3 dir = r * m_forward;
    dir.Normalize();
    dir *= step;
    Matrix4 T;
    T.SetTranslateVector(dir);
    t *= T;
    m_position = t * r;
}

void MovementBase2D::SetDepth(int d){
    m_position.Set(_43, d);
}

const Matrix4& MovementBase2D::GetPosition() const{
    return m_position;
}

void MovementBase2D::Update(float elapsed_time){

}


/////////////////////////////////////////////////////////

MovementController2D::MovementController2D() : MovementBase2D(),
    m_maxSpeed(5.0),
    m_maxRotSpeed(3.0),
    m_speed(0.0),
    m_rot(0.0)
{

}

MovementController2D::~MovementController2D(){

}




void MovementController2D::Forward(float speed){
    m_speed = speed;
}

void MovementController2D::Stop(){
    m_speed = 0.0;
   // m_rot = 0.0;
}

void MovementController2D::Reverse(float speed){
    m_speed = speed;
}


void MovementController2D::Rotate(float speed){
    m_rot = speed;
  //  std::cout << speed << std::endl;
    /*if(m_rot > m_maxRotSpeed)
        m_rot = m_maxRotSpeed;
    if(m_rot < -m_maxRotSpeed)
        m_rot = -m_maxRotSpeed;*/

}

void MovementController2D::Update(float et){
    float rot;
    Matrix4 t = m_position.GetTranslateMatrix();
    Matrix4 r = m_position.GetRotationMatrix();

    //
    rot = m_rot * et;
    Quaternion q;
    q.MakeFromEuler(0.0, 0.0, rot);
    Matrix4 R;
    q.GetRotationMatrix(&R);
    /*std::cout << m_rot << std::endl;
    std::cout << R << std::endl;*/


    //Vector3 dt(1,0,0);
   // Vector3 dir;

    r *= R;
    m_direction = Vector3(m_position[_11], m_position[_12], m_position[_13]); //  r * m_forward;
    //m_direction.Normalize();

    m_direction *= ( m_speed * et);


    Matrix4 T;
    T.SetTranslateVector(m_direction);
    //m_direction = r * m_forward;





    t *= T;



    m_position =  t * r;
}




ALICE_END
