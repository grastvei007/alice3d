/*
 * =====================================================================================
 *
 *       Filename:  billboard.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/12/2010 08:49:40 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef BILLBOARD_H
#define BILLBOARD_H

#include <alice/types.h>
#include <alice/renderdevice/model/model.h>
#include <alice/math/vector.h>

ALICE_BEGIN

class Billboard : public Model{
    public:
        Billboard();
        ~Billboard();

        void CalculateOrientation(const Vector3 *viewpoint);

    protected:
        int m_posx;
        int m_posy;
        size_t m_height;
        size_t m_width;
        int m_skinid;

};

ALICE_END

#endif


