/*
 * ModelManager.cpp
 *
 *  Created on: Apr 6, 2009
 *      Author: steini
 */

#include <renderdevice/RenderDevice.hpp>
#include <renderdevice/render/renderCube.h>
#include <renderdevice/render/renderMD2.h>
#include <framework/cube.h>
#include <renderdevice/RenderModel.hpp>

ALICE_BEGIN

ModelManager::ModelManager(){

}

ModelManager::~ModelManager(){

}


int ModelManager::AddModel(const RenderModel &rendermodel){
    RenderModel rm(rendermodel);
	m_models.push_back( rm );
	std::cerr << " mm: " << rm.GetNumberMeshes() << std::endl;
	return ( m_models.size()-1);
}

int ModelManager::AddModel(const Obj &obj){
    RenderModel rendermodel(obj);
    m_models.push_back( rendermodel);
    return (m_models.size()-1);
}

RenderModel ModelManager::GetModel(int id){
    RenderModel rm = m_models.at(id);
	return rm;
}
ObjectDrawable* ModelManager::GetObject(int id){
    return m_objects[id];
}

int ModelManager::AddModel(const ObjectScene &object){
    int id = -1; // error
    ObjectDrawable *newobject = NULL;
    //RenderMD2 *md2;
    switch( object.GetObjectId() ){
        case ALICE_MD2 :
        {
                auto md2 = *dynamic_cast<MD2*>(const_cast<ObjectScene*>(&object));
                newobject = new RenderMD2( md2);
            break;
        }
        case ALICE_CUBE :
            newobject = new RenderCube( object );
            break;

        default :
            std::cerr << "Unsupported object type: " << object.GetObjectId() << std::endl;
            break;
    }
    if( newobject ){
        m_objects.push_back( newobject );
        return m_objects.size() - 1;
    }

    return id;
}

ALICE_END
