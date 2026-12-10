/*
 * =====================================================================================
 *
 *       Filename:  rbb.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  11/20/2010 11:32:07 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include "include/rbb.h"

namespace alice{

Rbb::Rbb(const Matrix4 &mtx) : m_position(mtx), m_min(), m_max(){

}

Rbb::Rbb(const Rbb &rbb) :
    m_position(rbb.m_position),
    m_min(rbb.m_min),
    m_max(rbb.m_max)
{

}

void Rbb::SetMinMax(const Vector3 &min, const Vector3 &max){
    m_min = min;
    m_max = max;
}

const Matrix4& Rbb::GetPosition() const{
    return m_position;
}

const Vector3& Rbb::GetMin() const{
    return m_min;
}

const Vector3& Rbb::GetMax() const{
    return m_max;
}

bool Rbb::isInside(const Vector3 &point) const{
    if( m_min[0] < point[0] && m_max[0] > point[0] &&
        m_min[1] < point[1] && m_max[1] > point[1] ){
            return true;
    }
    return false;
}

bool Rbb::Collide(const Cbb &cbb) const{

    return true;
}

}; // end namespace alice

