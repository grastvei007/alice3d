/*
 * =====================================================================================
 *
 *       Filename:  renderCube.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  02/13/2011 09:10:40 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include <alice/renderdevice/render/renderCube.h>

ALICE_BEGIN

/*RenderCube::RenderCube(){

}*/

RenderCube::RenderCube(const Cube &cube){
    m_objectId = cube.GetObjectId();
    for(unsigned i=0; i<12; i++){
        //m_polygons[i] = cube.GetPolygon(i);
    }
}

RenderCube::RenderCube(const ObjectScene &obj){
    Cube *cube = (Cube*)&obj;
    m_objectId = cube->GetObjectId();
    m_polygons = new RenderPolygon*[12];
    for(unsigned i=0; i<12; i++){
        const Polygon& p = cube->GetPolygon(i);
        m_polygons[i] = new RenderPolygon( p );
    }
    m_skinId = 0;
}

RenderCube::~RenderCube(){
    for(unsigned i=0; i<12; i++){
        delete m_polygons[i];
    }
}

int RenderCube::GetObjectId() const{
    return m_objectId;
}

void RenderCube::Draw() const {
    for(unsigned i=0; i<12; i++){
        m_polygons[i]->Draw();
    }
}

void RenderCube::SetSkinId(int id){
    m_skinId = id;
}

int RenderCube::GetSkinId() const{
    return m_skinId;
}

ALICE_END
