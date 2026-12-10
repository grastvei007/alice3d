/*
 * =====================================================================================
 *
 *       Filename:  rectangle.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  10/11/2010 02:59:44 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include <alice/renderdevice/model/rectangle.h>
#include <alice/renderdevice/RenderDevice.hpp>
#include <alice/math/vector.h>
#include <iostream>
#include <alice/math/epsilon.h>
ALICE_BEGIN

/** \brief Construct a default 2 dimensional rectangle.

**/
Rectangle2D::Rectangle2D() :
    Model(),
    m_skinid(-1),
    m_skin(),
    m_plane()
//    m_position()
{
    m_modeltype = RECTANGLE2D;
    //SetSize(10.0, 10.0);
    Init();
    //std::cout << "Rectang";

}

Rectangle2D::Rectangle2D(const Rectangle2D &r) : Model(r),
    m_skinid( r.m_skinid),
    m_skin(r.m_skin),
    m_plane(r.m_plane)
{
    m_rectangle[0] = r.m_rectangle[0];
    m_rectangle[1] = r.m_rectangle[1];
}

Rectangle2D::~Rectangle2D(){

}

void Rectangle2D::Init(){
           //ccw
    Vector3 triangle1[3];
    Vec2    triangle1_uv[3];

    triangle1[0].Set( -1.0f, 1.0f, 0.0f); // top
    triangle1_uv[0].x = 0.0; triangle1_uv[0].y = 1.0;
    //triangle1[0].SwizzleYZ();
    triangle1[1].Set(-1.0f, -1.0f, 0.0f); // bootom left
    triangle1_uv[1].x = 0.0; triangle1_uv[1].y = 0.0;
   // triangle1[1].SwizzleYZ();

    triangle1[2].Set( 1.0f,-1.0f, 0.0f); // bootom right
    triangle1_uv[2].x = 1.0; triangle1_uv[2].y = 0.0;
    //triangle1[2].SwizzleYZ();

   /*triangle1[2].Set(0,y,0);
    triangle1[1].Set(x,y,0);
    triangle1[0].Set(x,0,0);*/
    m_rectangle[0].Set(triangle1, triangle1_uv, 3);

    triangle1[0].Set(-1.0, 1.0, 0); // top
    triangle1[1].Set(1.0, -1.0, 0);
    triangle1[2].Set(1.0, 1.0, 0);
    //triangle1[0].SwizzleYZ();
    //triangle1[1].SwizzleYZ();
    //triangle1[2].SwizzleYZ();
    m_rectangle[1].Set(triangle1, 3);
    m_sizex = 1;
    m_sizey = 1;
    //calculate plane.
    Vector3 edge1, edge2, normal;
    edge1.Set(triangle1[0][0] - triangle1[1][0], triangle1[0][1] - triangle1[1][1], triangle1[0][2] - triangle1[1][2]);
    edge2.Set(triangle1[0][0] - triangle1[2][0], triangle1[0][1] - triangle1[2][1], triangle1[0][2] - triangle1[2][2]);
    normal.Cross(edge1, edge2);
    normal.Normalize();
    m_plane.Set(triangle1[0], normal);
}


/** \brief Replaces the current skin.

    @param const Skin& s
**/
void Rectangle2D::AddSkin(const Skin &s){
    m_skin = s;
    RenderDevice *rd = rd->Instance();
    m_skinid = rd->GetSkinManager()->AddSkin(s);
    std::cout << m_skinid << std::endl;
}


/** \brief Get the skin.

    @return reference to the skin.

**/
const Skin& Rectangle2D::GetSkin() const{
    return m_skin;
}

int Rectangle2D::GetSkinID() const{
    return m_skinid;
}

/** \brief Set the current size of the rectangle.

    @param float x witdh x.
    @param float y height y.

**/
void Rectangle2D::SetSize(float x, float y){
    Vector3 scale(x/2.0, y/2.0, 0);
    m_rectangle[0].Scale(scale);
    m_rectangle[1].Scale(scale);
    m_sizex = x;
    m_sizey = y;

}

void Rectangle2D::Draw(){
    m_rectangle[0].Draw();
    m_rectangle[1].Draw();
}

Vector3 Rectangle2D::GetMax() const{
    Vector3 max( m_sizex/2.0, m_sizey/2.0, 0);

    return max;
}

Vector3 Rectangle2D::GetMin() const{
    Vector3 min(-m_sizex/2.0, -m_sizey/2.0, 0);

    return min;
}

/*Rectangle2D& Rectangle2D::operator=(const Rectangle2D &r){

    return *this;
}*/


/** \brief Determine the intersection point between the vector point and
            the Rectangle's center.

**/
Vector3 Rectangle2D::intersectionPoint(const Vector3 &p){
    Vector3 point;
    int quadrant = 0;
    if( p[0] >= 0){
        if(p[1] >= 0)
            quadrant = 1;
        else
            quadrant = 4;
    }else{
        if( p[1] >= 0)
            quadrant = 2;
        else
            quadrant = 3;
    }
    std::cout << "quadrant: " << quadrant << std::endl;
    if( quadrant==1){
        std::cout << "ds" << std::endl;
        if(p[0] < (m_sizex/2.0)){
            float s = (m_sizey/2.0)/p[1];
           // if( s > 1) return point; // error return nul vector
            point = p*s;
            return point;
        }else{
            float s = (m_sizex/2.0)/p[0];
            //if( s > 1) return point; // error return nul vector
            point = p*s;
            return point;
        }
    }
    if( quadrant == 2){
        if(point[0] < -(m_sizex/2.0)){
            float s = p[1]/(m_sizey/2.0);
            if( s > 1) return point;
            point = p * s;
            return point;
        }else{
            float s = p[0]/(m_sizex/2.0);
            if( s > 1) return point;
            point = p *s ;
            return point;
        }
    }

    std::cout << "ERROR" << std::endl;
    return point;
}

/** \brief Determine if a point is inside the borders of the rectangle.

    @param point a constant Vector3 referanse.
    @return The result.

**/
bool Rectangle2D::isInside(const Vector3 &point) const{
    if(point[0] <= (m_sizex/2.0) && point[0] >= (-m_sizex/2.0)){
        if(point[1] <= (m_sizey/2.0) && point[1] >= (-m_sizey/2.0)){
            return true;
        }
    }
    return false;
}

/** \brief Determine intersection with a ray.

    @param ray The ray to be tested.
    @param L the lenght of the ray.
    @return true if there is an intersection

**/
bool Rectangle2D::Intersect(const Ray &ray, float L)const{
    Vector3 start = ray.GetOrigon();
    Vector3 end = start + (ray.GetDirection() * L);
    float s, e;
    s = m_plane.DistanceTo(start);
    e = m_plane.DistanceTo(end);
    Epsilon_E4 es(s);
    Epsilon_E4 ee(e);
   // std::cout << "start: "<< start << std::endl << "end: " << end << std::endl;
    if( ee == 0.0 && es == 0.0){ // on plane
        if( !isInside(start) || !isInside(end)){

            return false; // not really true, the ray may still intercect.
        }

    }else{
        std::cout << "Intersect not fully implemennted" << std::endl;
    }
    std::cout << "Collision" << std::endl;
    return true;
}

bool Rectangle2D::Intersect(const Ray &ray, float L, Vector3 *p){
std::cout << "NA" << std::endl;
    return true;
}

float Rectangle2D::GetWidth() const{
    return m_sizex;
}

float Rectangle2D::GetHeight() const{
    return m_sizey;
}

ALICE_END

