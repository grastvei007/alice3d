/*
 * =====================================================================================
 *
 *       Filename:  rbb.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  11/20/2010 11:32:30 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef RBB_H
#define RBB_H

#include "matrix.h"
#include "vector.h"
#include "cbb.h"

namespace alice{

class Cbb;

/** \class Rbb
    \brief Rectangle bounding box

**/

class Rbb{
    public:
        Rbb(const Matrix4 &mtx);
        Rbb(const Rbb &rbb);

        void SetMinMax(const Vector3 &min, const Vector3 &max);

        const Matrix4& GetPosition() const;
        const Vector3& GetMin() const;
        const Vector3& GetMax() const;

        bool isInside(const Vector3 &point) const;

        //collision
        bool Collide(const Cbb &cbb) const;

    private:
        //const Rbb& operator=(const Rbb &r);
        const Matrix4   &m_position;
        Vector3         m_min;
        Vector3         m_max;
};

}; // end namespace alice

#endif

