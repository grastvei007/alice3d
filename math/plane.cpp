/*
 * =====================================================================================
 *
 *       Filename:  plane.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/13/2009 08:11:41 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#include "include/plane.h"

namespace alice{

/** /brief Construct a plane.

    The initial plane is in R3, and spans XY. The normal point in Z-direction.


**/
Plane::Plane(){
    m_vcPoint.Set(0,0,0);
    m_d = 0;
    m_vcNormal.Set(0,0,1);

}

Plane::Plane(const Vector3 &normal, float d) :
    m_vcPoint(0,0,1),
    m_vcNormal(normal),
    m_d(d)
{

}

Plane::Plane(const Vector3 &point, const Vector3 &normal) :
    m_vcPoint(point),
    m_vcNormal(normal)
{
    m_vcNormal.Normalize();
    m_d = -(m_vcPoint * m_vcNormal);
}

Plane::Plane(const Plane &plane){
        m_vcNormal = plane.m_vcNormal;
        m_vcPoint = plane.m_vcPoint;
        m_d = plane.m_d;
}

Plane::~Plane(){

}


void Plane::SetPoint(const Vector3& point){
    m_vcPoint = point;
}


void Plane::SetNormal(const Vector3& normal){
    m_vcNormal = normal;
    m_vcNormal.Normalize();
    m_d = -(m_vcPoint * m_vcNormal);
}

void Plane::Set(const Vector3 &p, const Vector3 &n){
    m_vcNormal = n;
    m_vcPoint = p;
    m_d = -(m_vcPoint * m_vcNormal);

}

const Vector3& Plane::GetPoint() const{
    return m_vcPoint;
}

const Vector3& Plane::GetNormal() const{
    return m_vcNormal;
}

float Plane::GetDistance() const{
    return m_d;
}


/** \brief Classify the location of a point.

    \return { BEHIND / IN_FRONT / ON }
    \param Vector3 point

**/
Tags Plane::Classify(const Vector3& point) const{
    float d = (point * m_vcNormal) - m_d ;

    if( d < 0){
        return Tags::Behind;
	}else if(d > 0){
        return Tags::InFront;
	}else{
        return Tags::On;
	}

}

/** \brief Calculate the distance to a point.

**/
float Plane::DistanceTo(const Vector3 &point) const{
    return ( (point * m_vcNormal) - m_d );
}


Plane& Plane::operator=(const Plane &plane){
    if( this != &plane){
        m_vcNormal = plane.m_vcNormal;
        m_vcPoint = plane.m_vcPoint;
        m_d = plane.m_d;

    }
    return *this;
}

}; // end namespace alice

