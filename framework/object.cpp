/*
 * =====================================================================================
 *
 *       Filename:  object.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  08/05/2010 05:50:30 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include<framework/object.h>

ALICE_BEGIN

ObjectScene::ObjectScene(const ObjectScene &obj) : MovementController3D(obj){
        m_renderID = obj.m_renderID;
        m_objectID = obj.m_objectID;
}

int ObjectScene::GetRenderID() const{
    return m_renderID;
}

int ObjectScene::GetObjectId() const{
    return m_objectID;
}

void ObjectScene::SetObjectID(int id){
    m_objectID = id;
}

void ObjectScene::SetRenderId(int id){
    m_renderID = id;
}


bool ObjectScene::Collide(ObjectScene *obj, int *type){
    return false;
}

void ObjectScene::DoCollide(int type){

}

float ObjectScene::GetRadius() const{
    return 1.0;
}
ALICE_END


