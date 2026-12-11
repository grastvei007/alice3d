/*
 * =====================================================================================
 *
 *       Filename:  main.cpp
 *
 *    Description:

 *
 *        Version:  1.0
 *        Created:  01/18/2011 04:45:53 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */



#include "headers/main.h"
#include <renderdevice/Skin.hpp>
#include <renderdevice/modelmanager.h>

int main(){
    Engine engine;
    engine.Init();
    engine.Run();


    std::cout << "End!" << std::endl;
    return 1;
}

Engine::Engine() :
    m_running(true),
    m_player(),
    m_bsp("dade_rage/dAde_rage.bsp")
  //  m_bsp("jstrq3dm1.bsp"),
//    m_cube()

{
    //m_controller = NULL;
    m_renderdevice = NULL;
    m_keyboard = NULL;
}

Engine::~Engine(){

}

void Engine::Run(){
    Timer timer;
    timer.Start();
    while(m_running){
       // m_player.Force( Vector3(0,-1,0) );
        Scene *scene = scene->Instance();
        const std::vector<ObjectScene*> &objects = scene->GetScene();

        timer.Stop();
            Ray ray = m_player.GetRay();
            // update object positions.
            for(unsigned int i=0; i<objects.size(); i++){
                objects[i]->Update(timer.TimeFromLast_sec() );
            }
            // collision check between objects.
            for(unsigned int i=0; i<objects.size(); i++){
                ObjectScene *current = objects[i];
                for(unsigned k=0; k<objects.size(); k++){
                    ObjectScene *obj = objects[k];
                    if( k != i){
                        int *t = new int;
                        if(current->Collide(obj, t) ){
                            std::cout << "t" << *t << std::endl;
                            current->DoCollide(*t);
                            obj->DoCollide(*t);
                            scene->Remove( i );
                        }
                    }
                }
            }
            // Collision with bsp
            for(unsigned i=0; i<objects.size(); i++){
                if( m_bsp.Collide( objects[i]->GetRay(), 1)){
                    objects[i]->DoCollide(200);
                    scene->Remove(i);
                    std::cout << "2lakdjlkadjlkf" << std::endl;
                }

            }

           // float l = (ray.GetDirection() * timer.TimeFromLast_sec()).GetLength();
            if( m_bsp.Collide( m_player.GetRay(), 1)){
                m_player.SetPosition( m_bsp.TraceCollide( m_player.GetRay(), 1));

            }else{
                m_player.Update( timer.TimeFromLast_sec() );
            }
            //}else{
              //  m_player.SetPosition( m_bsp.GetPointOfCollision() );
             //   std::cout << "Collide: " << m_bsp.GetPointOfCollision() << std::endl;
                //m_running = false;
          //  }

            // gravity
            Vector3 vcG(0.0, 0.0, -1.0);
          //  float L *= (timer.TimeFromLast_sec() *9.8);
            Vector3 p = m_player.GetPosition();
            Ray g(p, vcG);
            m_player.SetPosition( m_bsp.TraceCollide( g, 8));
            for(unsigned i=0; i<objects.size(); i++){
                g.Set( objects[i]->GetPosition().GetTranslationVector(), vcG);
                objects[i]->SetPosition( m_bsp.TraceCollide( g,8 ) );
                //std::cout << g << std::endl;
            }

        timer.Start();
        m_keyboard->Poll();
        if( m_keyboard->keyPressed(KEY_ESC)){
            m_running = false;
        }
        //m_renderdevice->SetViewMatrix( m_player.GetView() );
        m_renderdevice->BeginFrame();
            m_renderdevice->SetCamera( m_player.GetView(), m_player.GetPosition() );
            m_renderdevice->DrawEnvironment( m_player.GetPosition() );


            for(unsigned int i=0; i<objects.size(); i++){
               // std::cout << i << std::endl;
                m_renderdevice->PushMatrix();
                    m_renderdevice->MultMatrix( objects[i]->GetPosition()  );
                   //std::cout << objects[i]->GetPosition()  << std::endl;
                    m_renderdevice->DrawObject( objects[i]->GetRenderID() );
                m_renderdevice->PopMatrix();
            }

        m_renderdevice->EndFrame();

        //usleep(10000);
    }
}

void Engine::Init(){
    m_renderdevice = m_renderdevice->Instance();
    m_renderdevice->SetMode( ALICE_PERSPECTIVE, 0);
    m_keyboard = m_keyboard->Instance();
    Load();
    Scene *scene = scene->Instance();
//    m_cube.SetPosition(0,5, 500);

    /*Cube cube(10);
    cube.SetPosition(0,5, 300);
    int id = m_renderdevice->GetModelManager()->AddModel( &cube );
    cube.SetRenderId( id);

    scene->Insert( &cube );*/

    Skin skin;
    skin.AddTexture( ALICE_TEXTURE2D, "q2mdl-smoon/Ctf_b.jpg");
    int skinid = m_renderdevice->GetSkinManager()->AddSkin( skin );
    MD2 md2;
    md2.Load("q2mdl-smoon/tris.md2");
    int id = m_renderdevice->GetModelManager()->AddModel( md2 );
    md2.SetRenderId( id );
    ObjectDrawable *o = m_renderdevice->GetModelManager()->GetObject( id );
    o->SetSkinId( skinid );

    //md2.SetRotation(0, 1.54,0);
    md2.SetPosition(315, 200, 350);
    md2.SetRotationSpeedZ(1.0);
    scene->Insert( &md2);

    //md2.SetPosition(415, 45, 200);
    //scene->Insert( &md2);

}

/** \brief Load files.
**/
void Engine::Load(){
    m_renderdevice->SetEnvironment( m_bsp );

}



//////////////////////////////////////////////////////////////////////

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

const std::vector<ObjectScene*>& Scene::GetScene() const{
    return m_scene;
}
const ObjectScene* Scene::GetObject(unsigned int id) const{
    if(id < m_scene.size()){
        return m_scene[id];
    }
    return NULL;
}
void Scene::Insert( ObjectScene *o){
    ObjectScene *newobject = NULL;
    Bullet *b;
    Cube *cube;
    MD2 *md2;
    switch( o->GetObjectId() ){
        case ALICE_CUBE :
            cube = dynamic_cast<Cube*>(o);
            newobject = new Cube( *cube) ;
            break;
        case 100 :
             b = dynamic_cast<Bullet*>(o);
            std::cout << b->GetRenderID() << std::endl;
            newobject = new Bullet( *b );
            break;
        case ALICE_MD2 :
            md2 = dynamic_cast<MD2*>(o);
            newobject = new MD2( *md2 );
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
    ObjectScene *o = m_scene[id];
    std::vector<ObjectScene*>::iterator iter = m_scene.begin()+id;
    m_scene.erase(iter);
    delete o;
}
