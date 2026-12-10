/*
 * =====================================================================================
 *
 *       Filename:  ray.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  09/06/2009 09:07:19 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef RAY_H
#define RAY_H

#include "vector.h"
#include "aabb.h"
#include "obb.h"

namespace alice{

class Aabb;
class Obb;

class Ray{
    public:
        Ray();
        Ray(const Ray &ray);
        Ray(const Vector3 &origin, const Vector3 &direction);
        ~Ray();

        void Set(const Vector3 &origon, const Vector3 &direction);
        void SetOrigo(const Vector3 &o);

        const Vector3& GetOrigon() const;
        const Vector3& GetDirection() const;

        void DeTransform(const Matrix4 &m);

        bool Intersects(const Aabb &aabb, float *t) const;
        bool Intersects(const Aabb &aabb, float L, float *t) const;
        bool Intersects(const Obb &obb, float *t) const;
        bool Intersects(const Obb &obb, float L, float *t) const;

        Ray& operator=(const Ray &ray);
        friend std::ostream &operator<< (std::ostream &out, const Ray &ray);
    private:
        Vector3 m_vcOrigo;
        Vector3 m_vcDirection;

};

}; // end namespace alice

#endif


