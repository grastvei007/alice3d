/*
 * =====================================================================================
 *
 *       Filename:  renderMD2.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  02/14/2011 10:11:24 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include <alice/renderdevice/render/renderMD2.h>
#include <memory.h>
#include <GL/gl.h>

ALICE_BEGIN

RenderMD2::RenderMD2() : ObjectDrawable() {

}

RenderMD2::RenderMD2(const RenderMD2 &m) : MD2(m){
    m_renderArray = new Vec3[ m_nVertices ];
    m_skinID = m.m_skinID;
    SetAnimation( 0 );
}

RenderMD2::~RenderMD2(){

}

/** \brief Create an render model from a md2 container.

**/
RenderMD2::RenderMD2(const MD2 &md2) : MD2(md2){
    m_renderArray = new Vec3[ m_nVertices ];
    m_skinID = -1;
    SetAnimation( 0);
    /*animationList[21] = {
            {0,     39,     9},
            {40,    45,     10},
            {46,    53,     10},
            {54,    57,     7},
            {58,    61,     7},
            {62,    65,     7},
            {66,    71,     7},
            {72,    83,     7},
            {84,    94,     7},
            {95,    111,    10},
            {112,   122,    7},
            {123,   134,    6},
            {135,   153,    10},
            {154,   159,    7},
            {160,   168,    10},
            {169,   172,    7},
            {173,   177,    5},
            {178,   183,    7},
            {184,   189,    7},
            {190,   197,    7},
            {198,   198,    5},
        };*/
}

void RenderMD2::Draw() const{

}

void RenderMD2::Draw(float et) const{
    glPushAttrib( GL_POLYGON_BIT );
    glFrontFace( GL_CW );
    // enable backface culling
    glEnable( GL_CULL_FACE );
    //glEnable( GL_TEXTURE_2D );
    glCullFace( GL_BACK );
    //glColor3f(1.0, 0, 0);
    int *ptr = m_glCommands;
    while( int i = *( ptr++)){
        if( i < 0){
            glBegin( GL_TRIANGLE_FAN );
            i = -i;
        }else{
            glBegin( GL_TRIANGLE_STRIP );
        }
        for( ; i > 0; i--, ptr+=3){
            glTexCoord2f( ((float*)ptr)[0], ((float*)ptr)[1] );
            Vec3 v = m_renderArray[ ptr[2] ];
            glVertex3f( v.x, v.y, v.z);
           // std::cout << v.x << ", " << v.y << ", " << v.z << std::endl;
        }

        glEnd();
    }
    glDisable( GL_CULL_FACE );
    glPopAttrib();

}

void RenderMD2::SetSkinId(int id){
    m_skinID = id;
}


void RenderMD2::SetAnimation(int type){
    animateState.startFrame = 0;
    animateState.endFrame = 39;
    animateState.fps = 9;
    animateState.nextFrame = 1;
    animateState.type = type;

    animateState.currentFrame = 0;
}

/** \brief Interpolate the vertice list to get smooth animation.

**/
void RenderMD2::Interpolate(){

    for(int i=0; i<m_nVertices; i++){
        m_renderArray[i].x = m_verticeArray[ i + ( m_nVertices * animateState.currentFrame)].x * m_scale;
        m_renderArray[i].y = m_verticeArray[ i + ( m_nVertices * animateState.currentFrame)].y * m_scale;
        m_renderArray[i].z = m_verticeArray[ i + ( m_nVertices * animateState.currentFrame)].z * m_scale;
    }
}

int RenderMD2::GetSkinId() const{
    return m_skinID;
}

int RenderMD2::GetObjectId() const{
    return m_objectID;
}

ALICE_END

