/*
 * =====================================================================================
 *
 *       Filename:  renderCube.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  02/13/2011 09:10:00 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include <framework/types.h>
#include <framework/object.h>
#include <framework/cube.h>
#include <renderdevice/render/renderPolygon.h>



ALICE_BEGIN

class RenderCube : public ObjectDrawable{
    public:
        //RenderCube();
        ~RenderCube();
        RenderCube(const Cube &cube);
        RenderCube(const ObjectScene &obj);
        int GetObjectId() const;
        int GetSkinId() const;

        void Draw() const;
        void SetSkinId(int id);
    private:
        RenderPolygon **m_polygons;
        int m_objectId;
        int m_skinId;
};



ALICE_END

