#include <alice/renderdevice/render/renderPolygon.h>

#include<iostream>
#include <SDL/SDL_opengl.h>

ALICE_BEGIN

RenderPolygon::RenderPolygon() : Polygon(),
    m_visible(true)
{
    m_neigbours[0] = m_neigbours[1] = m_neigbours[3] = -1;

}

RenderPolygon::~RenderPolygon(){

}

RenderPolygon::RenderPolygon(const Polygon &polygon) : Polygon(polygon),
    m_visible(true)
{
    m_neigbours[0] = m_neigbours[1] = m_neigbours[3] = -1;
}

void RenderPolygon::Draw() const{
  //  std::cout << "Draw" << std::endl;
   if(m_texcoord){
 //      std::cout << "ddf" << std::endl;
       glBegin( GL_TRIANGLES );
        for(size_t i=0; i<m_numPoints; i++){
            glTexCoord2f( m_texcoord[i].x, m_texcoord[i].y ); glVertex3fv( m_points[i].toArray() );
        }


   }else{
        glBegin( GL_TRIANGLES);
        for(size_t i=0; i<m_numPoints; i++){
            //glNormal3fv( m_normals[i].toArray() );
            glVertex3fv( m_points[i].toArray() );
        }
        glEnd();
   }
}

void RenderPolygon::SetNeigbour(int edge, int id){
#if DEBUG
    if( (edge < 0) || (edge > 2))
        return;
#endif
    m_neigbours[edge] = id;
}

RenderPolygon& RenderPolygon::operator=(const RenderPolygon &p){
    //std::cout << "operator = does not work yet, renderpolygon" << std::endl;
    if( &p != this){
        Polygon::operator=(p);
        m_visible = p.m_visible;
        m_neigbours[0] = p.m_neigbours[0];
        m_neigbours[1] = p.m_neigbours[1];
        m_neigbours[2] = p.m_neigbours[2];
    }
    return *this;

}

ALICE_END

