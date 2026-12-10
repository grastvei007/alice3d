/*
 * =====================================================================================
 *
 *       Filename:  obb.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  12/11/2010 08:44:45 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include "include/obb.h"

namespace alice{

/** \brief Constructor.

    The default constructor, it creates an obb with identity matrix as
    position, and half axis [1,1,1]

**/
Obb::Obb(const Matrix4 &pos) :
    m_halfAxis(1.0, 1.0, 1.0),
    m_position(pos)
{

}

/** \brief Constructor

    @param &position A matrix to describe the position and orientation for the obb.
    @param &halfAxis A vector that describes the length for the axis.

**/
Obb::Obb(const Matrix4 &position, const Vector3 &halfAxis) :
    m_halfAxis(halfAxis),
    m_position(position)
{
}

/** \brief Destructor
**/
Obb::~Obb(){

}

void Obb::Set(const Vector3 &ha){
    m_halfAxis = ha;
}

const Matrix4& Obb::GetPosition() const{
    return m_position;
}

const Vector3& Obb::GetAxis() const{
    return m_halfAxis;
}

}; // end namespace alice


