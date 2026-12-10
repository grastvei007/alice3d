/*
 * =====================================================================================
 *
 *       Filename:  renderBsp.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  01/02/2011 01:35:52 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef RENDER_BSH_H
#define RENDER_BSP_H

#include <framework/types.h>
#include <framework/bsp.h>
#include <renderdevice/render/environment.h>

ALICE_BEGIN

class RenderBsp : public Bsp, public Environment{
    public:
        RenderBsp(const std::string &filename);
        RenderBsp(const Bsp &bsp);

        ~RenderBsp();

        void Draw(const Matrix4 &view);

    private:
        int findLeaf(const Vector3 &pos);
        void drawPolygon(const Face &face);

};

ALICE_END

#endif
