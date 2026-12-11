#include "engine.h"
#include "scene.h"
#include <QCloseEvent>
#include <framework/MD2.h>
#include <framework/timer.h>
#include <renderdevice/Skin.hpp>
#include <renderdevice/modelmanager.h>

namespace alice::engine{

Engine::Engine(QWidget *parent) : QOpenGLWidget(parent),
    m_running(true),
    m_player(),
    m_bsp("dade_rage/dAde_rage.bsp")
{}

void Engine::initializeGL()
{
    // The QOpenGLWidget itself IS the surface: Qt already created the native
    // window surface and the GL context and made it current before calling
    // this function. That is the Qt equivalent of Device::InitSDL()'s
    // SDL_SetVideoMode() call - so the QT branch in Device() stays empty
    // and InitGL()/InitCg() run against the context Qt gave us.
    m_renderdevice = RenderDevice::Instance(RenderDeviceType::QT);
    m_renderdevice->SetMode( ALICE_PERSPECTIVE, 0);
    resizeGL(width(), height()); // make sure the viewport matches the widget

    // Drive paintGL() like the SDL main loop did: a ~60 FPS timer that
    // requests repaints, instead of a blocking while(m_running) loop
    // (which would freeze Qt's event loop, so keyPressEvent would never fire).
    m_frameTimer = new QTimer(this);
    connect(m_frameTimer, &QTimer::timeout, this, [this]{ update(); });
    m_frameTimer->start(16);

    load();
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
}

void Engine::resizeGL(int w, int h)
{
    // Qt equivalent of handling SDL_VIDEORESIZE: keep the render device
    // viewport in sync with the widget size.
    if(!m_renderdevice || w <= 0 || h <= 0) return;

    m_renderdevice->SetSize(w, h);

    ALICE_VIEWPORT vp;
    vp.x      = 0;
    vp.y      = 0;
    vp.width  = w;
    vp.height = h;
    vp.minZ   = 0.1f;
    vp.maxZ   = 1000.0f;
    m_renderdevice->SetViewPort(&vp, 0);
    m_renderdevice->SetViewPort(0); // activates it -> glViewport(...)
}

void Engine::paintGL()
{
    // One frame per paintGL() call. The QTimer started in initializeGL()
    // requests repaints, replacing the SDL-style blocking main loop.
    if(!m_running) return;

    Timer timer;
    timer.Start();
    {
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
        // NOTE: the SDL-based alice::Keyboard is not usable on the Qt path
        // (SDL is never initialized), so ESC is handled via Qt's
        // keyPressEvent() instead - see below.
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
        // On the SDL path EndFrame() calls SDL_GL_SwapBuffers(); with SDL
        // uninitialized it is a safe no-op (returns -1). On Qt the buffer
        // swap happens implicitly when paintGL() returns (double buffering).
    }
}

void Engine::keyPressEvent(QKeyEvent *event)
{
    // Qt replacement for the SDL keyboard polling in the old main loop.
    if(event->key() == Qt::Key_Escape){
        m_running = false;
        close();
    }
    QOpenGLWidget::keyPressEvent(event);
}

void Engine::closeEvent(QCloseEvent *event)
{
    m_running = false;
    if(m_frameTimer){
        m_frameTimer->stop();
    }
    QOpenGLWidget::closeEvent(event);
}

void Engine::load()
{
    m_renderdevice->SetEnvironment( m_bsp );
}

}// end namespace