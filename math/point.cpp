/*
 * =====================================================================================
 *
 *       Filename:  point.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/14/2009 12:07:13 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#include "include/point.h"

namespace alice{

Point::Point(float x, float y, float z){
    m_point[0] = x;
    m_point[1] = y;
    m_point[2] = z;
}

Point::~Point(){

}

void Point::Set(float x, float y, float z){
    m_point[0] = x;
    m_point[1] = y;
    m_point[2] = z;
}

const float* Point::GetPoint() const{
    return m_point;
}


}; // end namespace alice

