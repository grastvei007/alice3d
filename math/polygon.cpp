#include "include/polygon.h"
#include <iostream>

namespace alice{

Polygon::Polygon() :
    m_numPoints(0),
    m_numTexcoord(0),
    m_numNormals(0),
    m_plane()
{
    m_points = NULL;
    m_normals = NULL;
    m_texcoord = NULL;

}

Polygon::Polygon(const Polygon &polygon) :
    m_numPoints(polygon.m_numPoints),
    m_numTexcoord(polygon.m_numTexcoord),
    m_numNormals(polygon.m_numNormals),
    m_plane(polygon.m_plane)
{
    if(m_numPoints > 0){
        m_points = new Vector3[m_numPoints];
        for(unsigned int i=0; i<m_numPoints; i++){
            m_points[i] = polygon.m_points[i];
        }
    }else{
        m_points = NULL;
    }
    if(m_numNormals > 0){
        if( polygon.m_normals){
            m_normals = new Vector3[m_numNormals];
            for(unsigned int i=0; i<m_numNormals; i++){
                m_normals[i] = polygon.m_normals[i];
            }
        }else{
            m_normals = NULL;
        }
    }else{
        m_normals = NULL;
    }
    if(m_numTexcoord > 0){
        if( polygon.m_texcoord){
            m_texcoord = new Vec2[m_numTexcoord];
            for(unsigned int i=0; i<m_numTexcoord; i++){
                m_texcoord[i].x = polygon.m_texcoord[i].x;
                m_texcoord[i].y = polygon.m_texcoord[i].y;
            }
        }else{
            m_texcoord = NULL;
        }
    }else{
        m_texcoord = NULL;
    }

}

Polygon::~Polygon(){
        if(m_points) delete [] m_points;
        if(m_normals) delete [] m_normals;
        if(m_texcoord) delete [] m_texcoord;
}


void Polygon::Set(Vector3 *points, size_t num){
    if(m_points) delete [] m_points;
    m_numPoints = num;
    m_points = new Vector3[num];
    for(size_t i=0; i<num; i++){
        m_points[i].Set(points[i][0], points[i][1], points[i][2] );
    }
}


void Polygon::Set(Vector3 *points, Vec2 *texcoord, size_t num){
    if(m_points) delete m_points;
    if(m_texcoord) delete m_texcoord;
    m_numPoints = num;
    m_numTexcoord = num;
    m_points = new Vector3[num];
    m_texcoord = new Vec2[num];
    for(size_t i=0; i<num; i++){
        m_points[i] = points[i];
        m_texcoord[i].x = texcoord[i].x;
        m_texcoord[i].y = texcoord[i].y;
    }
}


void Polygon::Set(Vector3 *points, Vec2 *texcoord, Vector3 *normal, size_t num, size_t numNormals){
    if(!points) return;
    if(m_points) delete m_points;
    if(m_texcoord) delete m_texcoord;
    if(m_normals) delete m_normals;
    m_numNormals = numNormals;
    if( normal ) m_normals = new Vector3[numNormals];
    if( points ) m_points = new Vector3[num];
    if( texcoord ) m_texcoord = new Vec2[num];
    m_numPoints = num;
    m_numTexcoord = num;
    for(size_t i=0; i<num; i++){
        m_points[i] = points[i];
        if( texcoord){
            m_texcoord[i].x = texcoord[i].x;
            m_texcoord[i].y = texcoord[i].y;
        }else{
          //  m_texcoord[i].x = 0.0;
          //  m_texcoord[i].y = 0.0;
        }
    }
    if( normal ){
        for(size_t i=0; i<numNormals; i++){
            m_normals[i] = normal[i];
        }
    }else{
        //TODO: calculate normals..
    }
}

size_t Polygon::GetNumberPoints() const{
    return m_numPoints;
}

size_t Polygon::GetNumberTexcoord() const{
    return m_numTexcoord;
}

size_t Polygon::GetNumberNormals() const{
    return m_numNormals;
}


const Vector3*  Polygon::GetPoints() const{
    return m_points;
}

const Vec2*     Polygon::GetTexcoord() const{
    return m_texcoord;
}

const Vector3*  Polygon::GetNormals() const{
    return m_normals;
}


void Polygon::SwizzleYZ(){
    if(m_points){
        for(unsigned int i=0; i<m_numPoints; i++){
            m_points[i].SwizzleYZ();
        }
    }
    if(m_normals){
        for(unsigned int i=0; i<m_numNormals; i++){
            m_normals[i].SwizzleYZ();
        }
    }
}

/** \brief Scale the polygon by a given constant.

**/
void Polygon::Scale(float s){
    for(size_t i=0; i<m_numPoints; ++i){
        m_points[i] *= s;
    }
}

/** \Brief Scale the polygon by a vector.

**/
void Polygon::Scale(const Vector3 &sv){
    for(size_t i=0; i<m_numPoints; ++i){
        m_points[i] *= sv;
    }
}

/** \brief Get an edge in the polygon.

    @param id the edge id [0, 1, 2]
    @return Vector3 the edge.

    The method assume the polygon is a triangle.

**/
Vector3 Polygon::GetEdge(int id) const{
#if DEBUG
    if( id < 0 || id > 2){
        std::cerr << "Error - Not valid egde: " << id << std::endl;
        Vector3 a;
        return a; // return a null vector
        //TODO: extend this to handle polygon that is not trianglular.
    }
#endif
    Vector3 edge;
    Vector3 a = m_points[id];
    if(id == 2) id = 0;
    else id++;
    Vector3 b = m_points[id];
    edge = a - b;
    return edge;
}


Polygon& Polygon::operator=(const Polygon &polygon){
    if(this != &polygon){
        m_numPoints = polygon.m_numPoints;
        m_numTexcoord = polygon.m_numTexcoord;
        m_numNormals = polygon.m_numNormals;
        m_plane = polygon.m_plane;

        if(m_numPoints > 0){
            m_points = new Vector3[m_numPoints];
            for(unsigned int i=0; i<m_numPoints; i++){
                m_points[i] = polygon.m_points[i];
            }
        }else{
            m_points = NULL;
        }
        if(m_numNormals > 0){
            m_normals = new Vector3[m_numNormals];
            for(unsigned int i=0; i<m_numNormals; i++){
                m_normals[i] = polygon.m_normals[i];
            }
        }else{
            m_normals = NULL;
        }
        if(m_numTexcoord > 0){
            m_texcoord = new Vec2[m_numTexcoord];
            for(unsigned int i=0; i<m_numTexcoord; i++){
                m_texcoord[i].x = polygon.m_texcoord[i].x;
                m_texcoord[i].y = polygon.m_texcoord[i].y;
            }
        }else{
            m_texcoord = NULL;
        }

    }
    return *this;
}


std::ostream &operator<< (std::ostream &out, const Polygon &polygon){
    out << "Polygon" << std::endl;
    out << "Number of points:    " << polygon.m_numPoints << std::endl;
    out << "Numer of Texcoords:  " << polygon.m_numTexcoord << std::endl;
    out << "Number of Normals:   " << polygon.m_numNormals << std::endl;
    if(polygon.m_points){
        out << "     -Points" << std::endl;
        for(size_t i=0; i<polygon.m_numPoints; i++){
                out << polygon.m_points[i] <<std::endl;
        }
    }


    return out;
}


}; // end namespace alice
