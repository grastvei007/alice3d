/*
 * =====================================================================================
 *
 *       Filename:  aabb.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  11/14/2010 08:32:12 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef AABB_H
#define AABB_H

#include "vector.h"
#include "ray.h"
#include "matrix4.h"

namespace alice{

class Aabb{
    public:
        Aabb();
        Aabb(const Vector3 &min, const Vector3 &max);
        ~Aabb();
        Aabb(const Aabb &aabb);

        void Set(const Vector3 &min, const Vector3& max);

        const Vector3& GetMin() const;
        const Vector3& GetMax() const;

        Aabb& operator=(const Aabb &aabb);

        //
        bool isInside(const Vector3 &point) const;
//        bool Intersect(const Ray &ray, float L) const;

    private:
        Vector3 m_vcMin;
        Vector3 m_vcMax;

};

}; // end namespace alice

#endif

