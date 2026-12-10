/*
 * =====================================================================================
 *
 *       Filename:  renderMD2.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  02/14/2011 10:10:53 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef RENDER_MD2_H
#define RENDER_MD2_H

#include <framework/types.h>
#include <framework/object.h>
#include <framework/MD2.h>
#include <math/include/vector.h>

ALICE_BEGIN

class RenderMD2 : public ObjectDrawable, public MD2{
    public:
        RenderMD2();
        RenderMD2(const MD2 &md2);
        RenderMD2(const RenderMD2 &m);
        ~RenderMD2();
        void Draw() const;
        void Draw(float et) const;
        void SetSkinId(int id);
        int GetSkinId() const;
        void SetAnimation(int type);
        void Interpolate();
        int GetObjectId() const;
    private:
        Vec3 *m_renderArray;
        /*int m_numVertex;
        int m_nGlCommands;
        int *m_glCommands;
        Vec3 *m_verticeArray;*/
        int m_skinID;

        struct animate{
            int startFrame;
            int endFrame;
            int fps;
            float currentTime;
            float oldTime;
            float interpolate;
            int type;
            int currentFrame;
            int nextFrame;
        };
        animate animateState;


        struct animation{
            int firstFrame;
            int lastFrame;
            int fps;
        };
        animation animationList[21];
};


ALICE_END


#endif

