/*
 * =====================================================================================
 *
 *       Filename:  obb.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  12/11/2010 08:44:12 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef OBB_H
#define OBB_H

#include "matrix.h"
#include "vector.h"

namespace alice{
/** \class Obb
    \brief Object bounding box. This is a bounding box that follows the
            objects position in world coordinates. Therefore, the obb has
            to be initialized with a position matrix for the object it holds.

**/

class Obb{
    public:
        Obb(const Matrix4 &position);
        Obb(const Matrix4 &position, const Vector3 &halfAxis);
        ~Obb();
        void Set(const Vector3 &halfaxis);
        const Matrix4& GetPosition() const;
        const Vector3& GetAxis() const;

    private:
        Vector3 m_halfAxis;
        const Matrix4 &m_position;

};

}; // end namespace alice

#endif

