/*
 * =====================================================================================
 *
 *       Filename:  glString.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  07/21/2010 08:06:54 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef GLSTRING_H
#define GLSTRING_H

#include <framework/types.h>
#include <math/include/matrix.h>

ALICE_BEGIN

class glString{
    public:
        glString();
        glString(const char* str);
        glString(const char* str, float time);
        ~glString();

        void SetPosition(int x, int y);
        void SetPosition(int x, int y, int z);

        bool isVisible() const;
        void Update(float et);
        void Draw();

    private:
        void CalculateAndLoadTexture(int ft);
        int m_textureid;
        char *m_str;
        float m_time;
        float m_fadetime;
        Matrix4 m_position;

};


ALICE_END

#endif

