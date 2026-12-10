/*
 * =====================================================================================
 *
 *       Filename:  aabb.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  11/14/2010 08:32:44 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include "include/aabb.h"
#include "include/matrix4.h"

namespace alice{

Aabb::Aabb():
    m_vcMin(),
    m_vcMax()
{

}

Aabb::Aabb(const Vector3 &min, const Vector3 &max) :
    m_vcMin(min),
    m_vcMax(max)
{
}

Aabb::Aabb(const Aabb& aabb) :
 m_vcMin(aabb.m_vcMin),
 m_vcMax(aabb.m_vcMax)
{

}

Aabb::~Aabb(){

}

void Aabb::Set(const Vector3 &min, const Vector3 &max){
    m_vcMax = max;
    m_vcMin = min;
}

const Vector3& Aabb::GetMax() const{
    return m_vcMax;
}

const Vector3& Aabb::GetMin() const{
    return m_vcMin;
}


Aabb& Aabb::operator=(const Aabb &aabb){
    if( this != &aabb){
        m_vcMax = aabb.m_vcMax;
        m_vcMin = aabb.m_vcMin;
    }
    return *this;
}

bool Aabb::isInside(const Vector3 &point) const{
    return true;
}

/*bool Aabb::Intersect(const Ray &ray, float L) const{
    Vector3 end = ray.GetOrigon() + ( ray.GetDirection() * L);
    return true;
}*/

}; // end namespace alice

