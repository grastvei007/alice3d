/*
 * =====================================================================================
 *
 *       Filename:  cube.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  01/15/2011 10:04:16 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#include <framework/cube.h>

ALICE_BEGIN

/** \brief Constructor, construct a cube.

    The default cube has dimensions [1,1,1]
**/
Cube::Cube(){
    m_objectID = ALICE_CUBE;
    Init();
    m_radius = 0.0;
    for(unsigned i=0; i<12; i++){
        const Vector3 *p = m_polygons[i].GetPoints();
        for(unsigned k=0; k<m_polygons[i].GetNumberPoints(); k++){
            if( p[k].GetLength() > m_radius )
                m_radius = p[k].GetLength();
        }
    }

}

/** \brief Constructor

    Construct a cube with dimensions [s,s,s]

    @param s the dimension for the cube.

**/
Cube::Cube(float s){
    Init();
    for(int i=0; i<12; i++){
        m_polygons[i].Scale(s);
    }
    m_objectID = ALICE_CUBE;
    m_radius = 0.0;
    for(unsigned i=0; i<12; i++){
        const Vector3 *p = m_polygons[i].GetPoints();
        for(unsigned k=0; k<m_polygons[i].GetNumberPoints(); k++){
            if( p[k].GetLength() > m_radius )
                m_radius = p[k].GetLength();
        }
    }
}

Cube::Cube(const Cube &cube) : ObjectScene(cube){
   Init();
   m_radius = cube.m_radius;
}

Cube::Cube(const ObjectScene &obj) : ObjectScene(obj){
    //m_renderID = obj.GetRenderID();
    //m_position = obj.GetPosition();
    m_radius = obj.GetRadius();

}

Cube::~Cube(){

}


void Cube::Init(){
    Vector3 v1(1.000000, -1.000000, -1.000000);
    Vector3 v2(1.000000, -1.000000, 1.000000);
    Vector3 v3(-1.000000, -1.000000, 1.000000);
    Vector3 v4(-1.000000, -1.000000, -1.000000);
    Vector3 v5(1.000000, 1.000000, -1.000000);
    Vector3 v6(0.999999, 1.000000, 1.000000);
    Vector3 v7(-1.000001, 1.000000, 0.999999);
    Vector3 v8(-1.000000, 1.000000, -1.000000);

    Vector3 vn1(0.000000, 0.000000, -1.000000);
    Vector3 vn2(-1.000000, -0.000000, -0.000000);
    Vector3 vn3(-1.000000, 0.000000, -0.000001);
    Vector3 vn4(0.000000, -0.000000, 1.000000);
    Vector3 vn5(-0.000001, 0.000000, 1.000000);
    Vector3 vn6(1.000000, -0.000000, 0.000000);
    Vector3 vn7(0.000000, 1.000000, -0.000000);
    Vector3 vn8(0.000000, -1.000000, 0.000000);

    //face
    Vector3 points[3];
    Vector3 normals[3];

    points[0] = v5; points[1] = v1; points[2] = v8;
    normals[0] = vn1; normals[1] = vn1; normals[2] = vn1;
    m_polygons[0].Set( points, NULL, normals, 3, 3);

    points[0] = v1; points[1] = v4; points[2] = v8;
    m_polygons[1].Set( points, NULL, normals, 3, 3);

    points[0] = v3; points[1] = v7; points[2] = v4;
    normals[0] = vn2; normals[1] = vn2; normals[2] = vn2;
    m_polygons[2].Set( points, NULL, normals, 3, 3);

    points[0] = v7; points[1] = v8; points[2] = v4;
    normals[0] = vn3; normals[1] = vn3; normals[2] = vn3;
    m_polygons[3].Set( points, NULL, normals, 3, 3);

    points[0] = v2; points[1] = v6; points[2] = v3;
    normals[0] = vn4; normals[1] = vn4; normals[2] = vn4;
    m_polygons[4].Set( points, NULL, normals, 3, 3);

    points[0] = v6; points[1] = v7; points[2] = v3;
    normals[0] = vn5; normals[1] = vn5; normals[2] = vn5;
    m_polygons[5].Set( points, NULL, normals, 3, 3);

    points[0] = v1; points[1] = v5; points[2] = v2;
    normals[0] = vn6; normals[1] = vn6; normals[2] = vn6;
    m_polygons[6].Set( points, NULL, normals, 3, 3);

    points[0] = v5; points[1] = v6; points[2] = v2;
    m_polygons[7].Set( points, NULL, normals, 3, 3);

    points[0] = v5; points[1] = v8; points[2] = v7;
    normals[0] = vn7; normals[1] = vn7; normals[2] = vn7;
    m_polygons[8].Set( points, NULL, normals, 3, 3);

    points[1] = v7; points[2] = v6;
    m_polygons[9].Set( points, NULL, normals, 3, 3);

    points[0] = v1; points[1] = v2; points[2] = v3;
    normals[0] = vn8; normals[1] = vn8; normals[2] = vn8;
    m_polygons[10].Set( points, NULL, normals, 3, 3);

    points[1] = v3; points[2] = v4;
    m_polygons[11].Set( points, NULL, normals, 3, 3);
    /*
    f 5//1 1//1 8//1 ok
    f 1//1 4//1 8//1 ok
    f 3//2 7//2 4//2 ok
    f 7//3 8//3 4//3 ok
    f 2//4 6//4 3//4 ok
    f 6//5 7//5 3//5 ok
    f 1//6 5//6 2//6 ok
    f 5//6 6//6 2//6 ok
    f 5//7 8//7 7//7 ok
    f 5//7 7//7 6//7 ok
    f 1//8 2//8 3//8 ok

    f 1//8 3//8 4//8
    */
}

const Polygon& Cube::GetPolygon(unsigned id) const{
    return m_polygons[id];
}
float Cube::GetCollisionRadius(){
    return m_radius;
}
ALICE_END
