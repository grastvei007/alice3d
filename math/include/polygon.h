#ifndef POLYGON_H
#define POLYGON_H

#include "vector.h"
#include "plane.h"

namespace alice{

class Polygon{
    public:
        Polygon();
        virtual ~Polygon();
        Polygon( const Polygon &polygon);

        void Set(Vector3 *points, size_t num);
        void Set(Vector3 *points, Vec2 *texcoord, size_t num);
        void Set(Vector3 *points, Vec2 *texcoord, Vector3 *normal, size_t num, size_t numNormals);

        size_t GetNumberPoints() const;
        size_t GetNumberTexcoord() const;
        size_t GetNumberNormals() const;

        const Vector3*  GetPoints() const;
        const Vec2*     GetTexcoord() const;
        const Vector3*  GetNormals() const;
        void SwizzleYZ();
        void Scale(float s);
        void Scale(const Vector3 &sv);
        Vector3 GetEdge(int id) const;

        Polygon& operator=(const Polygon &polygon);

        friend std::ostream &operator<< (std::ostream &out, const Polygon &polygon);
    protected:
        size_t      m_numPoints;
        size_t      m_numTexcoord;
        size_t      m_numNormals;
        Vector3     *m_points;
        Vector3     *m_normals;
        Vec2        *m_texcoord;
        Plane       m_plane;

};

}; // end namespace alice

#endif
