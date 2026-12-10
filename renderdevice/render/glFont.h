/*
 * =====================================================================================
 *
 *       Filename:  glFont.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/12/2010 12:42:54 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef GLFONT_H
#define GLFONT_H

#include <alice/types.h>
#include <alice/math/polygon.h>

ALICE_BEGIN

class glFont{
    public:
        glFont();
        glFont(const char* str);
        glFont(const glFont &gf);
        ~glFont();

        void SetPosition(int x, int y);

    private:
        char* m_str;
        int m_x;
        int m_y;
};

ALICE_END
#endif


