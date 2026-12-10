#include "scene.h"

#include "bullet.h"
#include <framework/cube.h>
#include <framework/MD2.h>

Scene::Scene(){
}
Scene::~Scene(){
    for(unsigned int i=0; i<m_scene.size(); i++){
        delete m_scene[i];
    }
}

Scene* Scene::m_instance = NULL;

Scene* Scene::Instance(){
    if(!m_instance)
        m_instance = new Scene();
    return m_instance;
}

const std::vector<alice::ObjectScene*>& Scene::GetScene() const{
    return m_scene;
}
const alice::ObjectScene* Scene::GetObject(unsigned int id) const{
    if(id < m_scene.size()){
        return m_scene[id];
    }
    return NULL;
}
void Scene::Insert( alice::ObjectScene *o){
    alice::ObjectScene *newobject = NULL;
    Bullet *b;
    alice::Cube *cube;
    alice::MD2 *md2;
    switch( o->GetObjectId() ){
    case alice::ALICE_CUBE :
        cube = dynamic_cast<alice::Cube*>(o);
        newobject = new alice::Cube( *cube) ;
        break;
    case 100 :
        b = dynamic_cast<Bullet*>(o);
        std::cout << b->GetRenderID() << std::endl;
        newobject = new Bullet( *b );
        break;
    case alice::ALICE_MD2 :
        md2 = dynamic_cast<alice::MD2*>(o);
        newobject = new alice::MD2( *md2 );
        std::cerr << "Insert MD2 object!" << std::endl;
        break;
    default :
        std::cerr << "Scene - Unsupported object: " << o->GetObjectId() << std::endl;
        break;

    }
    if( newobject)
        m_scene.push_back(newobject);
}

void Scene::Remove(int id){
    alice::ObjectScene *o = m_scene[id];
    std::vector<alice::ObjectScene*>::iterator iter = m_scene.begin()+id;
    m_scene.erase(iter);
    delete o;
}
