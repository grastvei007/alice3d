/*
 * =====================================================================================
 *
 *       Filename:  plane.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/13/2009 07:54:51 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef PLANE_H
#define PLANE_H


#include "vector.h"

namespace alice{

enum class Tags
{
    On = 0,
    Behind = -1,
    InFront = 1
};

class Plane{
    public:
        Plane();
        Plane(const Vector3 &point, const Vector3 &normal);
        Plane(const Vector3 &normal, float d);
        Plane(const Plane &plane);
        ~Plane();

        void SetPoint(const Vector3& point);
        void SetNormal(const Vector3& normal);
        void Set(const Vector3 &point, const Vector3 &normal);

        const Vector3& GetPoint() const;
        const Vector3& GetNormal() const;
        float GetDistance() const;

        Tags Classify(const Vector3 &point) const;
        float DistanceTo(const Vector3 &point) const;

        Plane& operator=(const Plane &plane);

    private:
        Vector3 m_vcPoint;
        Vector3 m_vcNormal;
        float   m_d;
};

};//end namespace alice

#endif


