/*
 * =====================================================================================
 *
 *       Filename:  glString.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  07/21/2010 08:07:43 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include <alice/renderdevice/render/glString.h>
#include <string.h>
#include <GL/gl.h>

ALICE_BEGIN

glString::glString() :
    m_textureid(-1),
    m_str(NULL),
    m_time(0.0),
    m_fadetime(2.0),
    m_position()
{

}

glString::~glString(){
    if(m_str) delete [] m_str;

}

glString::glString(const char* str) :
    m_textureid(-1),
    m_str(NULL),
    m_time(0.0),
    m_fadetime(2.0),
    m_position()
{
    m_str = new char[strlen(str)];
    memcpy(m_str, str, strlen(str));
}

glString::glString(const char* str, float time) :
    m_textureid(-1),
    m_str(NULL),
    m_time(time),
    m_fadetime(2.0),
    m_position()
{
    m_str = new char[strlen(str)];
    memcpy(m_str, str, strlen(str));
}


void glString::SetPosition(int x, int y){
    m_position.Set(_41, x);
    m_position.Set(_42, y);
}

void glString::SetPosition(int x, int y, int z){
    m_position.Set(_41, x);
    m_position.Set(_42, y);
    m_position.Set(_43, z);
}

bool glString::isVisible() const{
    if(m_time > 0)
        return true;
    return false;
}

void glString::Update(float et){
    if(m_time >=0)
        m_time -= et;
}

void glString::Draw(){
    if(m_time > 0){
        glMultMatrixf(m_position.toArray());
        glEnable (GL_BLEND);
        glBlendFunc (GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        //Draw

        glDisable( GL_BLEND );
        glPopMatrix();


    }
}


/** \brief create a texture used to render the string.

    \param (int) texture id to font texture.

**/
void glString::CalculateAndLoadTexture(int ft){

}

ALICE_END


