/*
 * =====================================================================================
 *
 *       Filename:  jpg.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/26/2009 07:00:39 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef JPG_H
#define JPG_H

#include <framework/types.h>
#include "image.h"

ALICE_BEGIN

class JPG : public Image{
    public:
        JPG();
        JPG(const char *filename);
        virtual ~JPG();


        // virtual functions
        const char* GetData() const;
        int GetWidth() const;
        int GetHeight() const;
        const char* GetFilename() const;

protected:
    int m_width;
    int m_height;
    char *m_cpData;
    char *m_cpFilename;
};


ALICE_END
#endif

