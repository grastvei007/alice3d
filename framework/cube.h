/*
 * =====================================================================================
 *
 *       Filename:  cube.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  01/15/2011 10:03:46 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#ifndef CUBE_H
#define CUBE_H

#include <framework/types.h>
#include <math/include/polygon.h>
#include <framework/object.h>

ALICE_BEGIN

class Cube : public ObjectScene{
    public:
        Cube();
        Cube(float s);
        Cube(const Cube &cube);
        Cube(const ObjectScene &obj);
        virtual ~Cube();
        float GetCollisionRadius();
        const Polygon& GetPolygon(unsigned id) const;
    protected:
        void Init();
        Polygon m_polygons[12];
        float m_radius;

};


ALICE_END

#endif
