/*
 * =====================================================================================
 *
 *       Filename:  movementcontroller.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  08/01/2009 08:22:00 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include <framework/movementcontroller.h>
#include <math/include/quaternion.h>
#include <math/include/math.h>
#if DEBUG
    #include <iostream>
#endif

ALICE_BEGIN

MovementBase3D::MovementBase3D() : m_position(), m_force(),
    m_rotation(),
    m_view(),
    m_pos(0,0,0),
    m_direction(0,0,-1),
    m_lookat(0,0,-1)
{

}

MovementBase3D::MovementBase3D(const MovementBase3D &m) : m_position(m.m_position), m_force(m.m_force){
    m_rotation = m.m_rotation;
    m_pos = m.m_pos;
    m_view = m.m_view;
    m_direction = m.m_direction;
    m_lookat = m.m_lookat;
}


MovementBase3D::~MovementBase3D(){

}

void MovementBase3D::SetPosition(float x, float y, float z){
    m_position.Set(_41, x);
    m_position.Set(_42, y);
    m_position.Set(_43, z);
    m_pos.Set(x,y,z);
}


void MovementBase3D::SetPosition(const Vector3 &pos){
    m_pos = pos;
    //m_position.SetTranslateVector(pos);
}


void MovementBase3D::SetRotation(float x, float y, float z){
    Quaternion q;
    q.MakeFromEuler(x,y,z);
    m_rotation *= q;
    m_rotation.Normalize();
    m_rotation.GetRotationMatrix( &m_view );

}


void MovementBase3D::SetRotation(const Vector3 &rot){
    SetRotation( rot[0], rot[1], rot[2] );
}

void MovementBase3D::SetRotation(const Matrix4 &rot){
    m_rotation = rot.toQuaternion();
}


const Matrix4& MovementBase3D::GetPosition(){
    m_rotation.GetRotationMatrix( &m_position );
    m_position.SetTranslateVector( m_pos );
    return m_position;
}

/** \brief Add an external force that interact with the object.

**/
void MovementBase3D::AddForce(const Vector3 &force){
    m_force = force;
}

/** \brief a view matrix for the controller.

    @return Matrix4 a view matrix from the controllers position and orientation.

**/
Matrix4 MovementBase3D::GetView() const{
    Matrix4 view = m_position.GetRotationMatrix();//.Inverse();
    view.Transpose();
    Vector3 pos = m_position.GetTranslationVector();
    pos.Negate();
    view.SetTranslateVector( pos );

    return view;//m_position.Inverse();
}

void MovementBase3D::Update(float et){
//    std::cout << "speed: " << m_speed << std::endl;
    Matrix4 t = m_position.GetTranslateMatrix();
    Matrix4 r = m_position.GetRotationMatrix();

    Vector3 dir = m_position.GetDirection();//(m_position[_31], m_position[_32], m_position[_33]);
    dir.Normalize();
  //  dir += m_force;
    Matrix4 T;
    T.SetTranslateVector( dir );

    t *= T;

    m_position =  t * r;

}


const Matrix4& MovementBase3D::GetRotation() const{
    //std::cout << "alkdfjlakdjflkadj" << std::endl;
    return m_view;
}

const Vector3& MovementBase3D::GetPos() const{
//    m_pos = m_position.GetTranslationVector();
    return m_pos;
}



///////////////////////////////////////////////////////////////////////////
///             MOVEMENTCONTROLLER3D
//////////////////////////////////////////////////////////////////////////

MovementController3D::MovementController3D() : MovementBase3D(),
    m_maxRotSpeedX(5.0),
    m_maxRotSpeedY(5.0),
    m_maxRotSpeedZ(5.0),
    m_rotX(0.0),
    m_rotY(0.0),
    m_rotZ(0.0),
    m_maxSpeed(10.0),
    m_speed(0.0)

{

}

MovementController3D::MovementController3D(const MovementController3D &mv) : MovementBase3D(mv),
    m_maxRotSpeedX(mv.m_maxRotSpeedX),
    m_maxRotSpeedY(mv.m_maxRotSpeedY),
    m_maxRotSpeedZ(mv.m_maxRotSpeedZ),
    m_rotX(mv.m_rotX),
    m_rotY(mv.m_rotY),
    m_rotZ(mv.m_rotZ),
    m_maxSpeed(mv.m_maxSpeed),
    m_speed(mv.m_speed)

{

}

MovementController3D::~MovementController3D(){

}

void MovementController3D::Update(float et){
    Quaternion frame;
    float x = m_rotX * et;
    float y = m_rotY * et;
    float z = m_rotZ * et;

    if( x > PI2 )
        x -= PI2;
    else if( x < -PI2)
        x += PI;
    if( y > PI2)
        y -= PI2;
    else if( y < -PI2)
        y += PI2;
    if( z > PI2)
        z -= PI2;
    else if( z < -PI2)
        z += PI2;

    frame.MakeFromEuler( x, y, z);

    m_rotation *= frame;
    m_rotation.Normalize();
    m_rotation.GetRotationMatrix( &m_view );
  //  q.GetRotationMatrix( &m_view );
  //  std::cout << "MM " << m_direction << std::endl;
    Vector3 dir = m_direction * m_view;
//std::cout << "W" << std::endl << m_view << std::endl;
    //dir.Normalize();
   // std::cout << "D: " << dir << std::endl;
    m_lookat = dir;

    if( m_speed != 0.0){
      //  std::cout << "speed " << m_speed << std::endl;
        Vector3 vel = dir * (et * m_speed);
      //  std::cout << "vel: " << vel << std::endl;
        m_pos += vel;
     //   std::cout << "pos" << m_pos << std::endl;
    }

}


/** \brief Set maximum rotation speed around x-axis.

**/
void MovementController3D::SetMaxRotationX(float x){
    m_maxRotSpeedX = x;
}

/** \brief Setmaximum rotation speed around y-axis.

**/
void MovementController3D::SetMaxRotationY(float y){
    m_maxRotSpeedY = y;
}


/** \brief Set maximum rotation speed around z-axis

**/
void MovementController3D::SetMaxRotationZ(float z){
    m_maxRotSpeedZ = z;
}

/** \brief Set maximum rotation speed.

    @param x max rotation speed around x-axis.
    @param y max rotation speed around y-axis.
    @param z max rotation speed around z-axis.

**/
void MovementController3D::SetMaxRotation(float x, float y, float z){
    m_maxRotSpeedX = x;
    m_maxRotSpeedY = y;
    m_maxRotSpeedZ = z;
}

/** \Set maximum speed.

**/
void MovementController3D::SetMaxSpeed(float s){
    m_maxSpeed = s;
}


/** \brief Set current rotation speed around x-axis.

**/
void MovementController3D::SetRotationSpeedX(float x){
    if( fabs(x) < m_maxRotSpeedX)
        m_rotX = x;
    else{
        if( x > 0)
            m_rotX = m_maxRotSpeedX;
        else
            m_rotX = -m_maxRotSpeedX;
    }
}

/** \brief Set current rotation speed around y-axis.

**/
void MovementController3D::SetRotationSpeedY(float y){
    if( fabs(y) < m_maxRotSpeedY)
        m_rotY = y;
    else{
        if( y > 0)
            m_rotY = m_maxRotSpeedY;
        else
            m_rotY = -m_maxRotSpeedY;
    }
}

/** \brief Set current rotation speed around y-axis.

**/
void MovementController3D::SetRotationSpeedZ(float z){
    if( fabs(z) < m_maxRotSpeedZ)
        m_rotZ = z;
    else{
        if( z > 0)
            m_rotZ = m_maxRotSpeedZ;
        else
            m_rotZ = -m_maxRotSpeedZ;
    }
}

/** \brief Set current rotation speeds around all axis.

**/
void MovementController3D::SetRotationSpeed(float x, float y, float z){
    SetRotationSpeedX(x);
    SetRotationSpeedY(y);
    SetRotationSpeedZ(z);
}

/** \brief Set current speed.

**/
void MovementController3D::SetSpeed(float s){
    if( fabs(s) < m_maxSpeed)
        m_speed = s;
    else{
        if( s > 0)
            m_speed = m_maxSpeed;
        else
            m_speed = -m_maxSpeed;
    }
}

/** \brief Get a ray for the controller.


    The ray has the same position as the movement controller,
    and direction the same as forward.
    @See class ray

**/
Ray MovementController3D::GetRay() const{
     Vector3 dir = m_direction * m_view;
     if( m_speed < 0)
        dir.Negate();
    Ray ray(m_pos, dir );
    return ray;

}


///////////////////////////////////////////////////////////////////////////////////////
///             XBOX controller
////////////////////////////////////////////////////////////////////////////////////

MovementController3DXbox::MovementController3DXbox() : MovementController3D(), m_sensitivity(10000)
   // m_rotation(),
   // m_view(),
   // m_position(0,0,0),
   // m_direction(0,0,-1),
   // m_lookat(0,0,-1)
{
   /* m_maxRotSpeedX = 0.1;
    m_maxRotSpeedY = 0.1;
    m_maxRotSpeedZ = 0.1;*/
}

MovementController3DXbox::~MovementController3DXbox(){

}

void MovementController3DXbox::Update(float et){
   //std::cout << et << std::endl;
    Quaternion frame;
    float x = m_rotX * et;
    float y = m_rotY * et;
    float z = m_rotZ * et;

    if( x > PI2 )
        x -= PI2;
    else if( x < -PI2)
        x += PI;
    if( y > PI2)
        y -= PI2;
    else if( y < -PI2)
        y += PI2;
    if( z > PI2)
        z -= PI2;
    else if( z < -PI2)
        z += PI2;

    frame.MakeFromEuler( x, y, z);

    m_rotation *= frame;
    m_rotation.Normalize();
    m_rotation.GetRotationMatrix( &m_view );
  //  q.GetRotationMatrix( &m_view );
  //  std::cout << "MM " << m_direction << std::endl;
    Vector3 dir = m_direction * m_view;
//std::cout << "W" << std::endl << m_view << std::endl;
    //dir.Normalize();
   // std::cout << "D: " << dir << std::endl;
    m_lookat = dir;

    if( m_speed != 0.0){
      //  std::cout << "speed " << m_speed << std::endl;
        Vector3 vel = dir * (et * m_speed);
      //  std::cout << "vel: " << vel << std::endl;
        m_pos += vel;
     //   std::cout << "pos" << m_pos << std::endl;
    }
}


void MovementController3DXbox::SetRotationSpeedX(float x){
  //  x /= 2;
    if( fabs(x) < m_sensitivity){
        m_rotX = 0.0;
    }else{
        m_rotX = (x/32767.0)*m_maxRotSpeedX;
    }
}
void MovementController3DXbox::SetRotationSpeedY(float y){
  //  y /= 2;
    if( fabs(y) < m_sensitivity){
        m_rotY = 0.0;
    }else{
        m_rotY = (y/32767.0)*m_maxRotSpeedY;
    }
}
void MovementController3DXbox::SetRotationSpeedZ(float z){
    if(fabs(z) < m_sensitivity){
        m_rotZ = 0.0;
    }else{
        m_rotZ = (z/32767.0)*m_maxRotSpeedZ;
    }
}
void MovementController3DXbox::SetRotationSpeed(float x, float y, float z){

}

void MovementController3DXbox::SetSpeed(float s){
    if(fabs(s) < m_sensitivity){
        m_speed = 0.0;
    }else{
        m_speed = (s/32767.0)*m_maxSpeed;
    }
}

/*Matrix4 MovementController3DXbox::GetRotation(){
    return m_view;
}

Vector3 MovementController3DXbox::GetPosition(){
    return m_position;
}*/
ALICE_END
