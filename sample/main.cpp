#include<iostream>
#include <framework/bsp.h>
#include <renderdevice/RenderDevice.hpp>
#include <renderdevice/modelmanager.h>
#include <renderdevice/Skin.hpp>
#include <renderdevice/model/rectangle.h>
#include <framework/Bitfields.h>
#include <framework/obj.h>
#include <io/Keyboard.h>
#include <framework/timer.h>
#include <framework/object.h>
#include <framework/MD2.h>

/*
#include <chrono>
#include <thread>
*/

using namespace alice;


int main(){

    RenderDevice *rd = rd->Instance();
   // rd->InitCg();
    rd->SetMode( ALICE_PERSPECTIVE, 0);
    rd->SetViewLookAt( Vector3(0,0,100), Vector3(0,0,0), Vector3(0,1,0));



    Skin skin;
    skin.AddTexture( ALICE_TEXTURE2D, "q2mdl-smoon/Ctf_b.jpg");
    int skinid = rd->GetSkinManager()->AddSkin( skin );
    std::cout << "skinid: " << skinid << std::endl;
        MD2 md2;
      //  md2.Load("doom/Demon/demon-body.md2");
    //md2.Load("doom/Revenant/Revenant.md2");

    md2.Load("q2mdl-smoon/tris.md2");
    int id = rd->GetModelManager()->AddModel( md2 );
    ObjectDrawable *o = rd->GetModelManager()->GetObject( id );
    o->SetSkinId( skinid );

    md2.SetRotation(1,0,0);

    bool run = true;

    Keyboard *kb = kb->Instance();
    Timer timer;
    timer.Start();
    while(run){
        timer.Stop();
//        float t = timer.TimeFromLast_sec();
//        cube.Update( t );
        timer.Start();
        kb->Poll();
        if( kb->keyPressed( KEY_ESC ) )
            run = false;
        rd->BeginFrame();
            rd->PushMatrix();
            rd->MultMatrix( md2.GetPosition() );
    //std::cout << md2.GetPosition() << std::endl;
            rd->DrawObject( id );
            rd->PopMatrix();
       rd->EndFrame();

       //usleep(1000);
       //std::this_thread::sleep_for(std::chrono::microseconds(1000));
    }


  //rd->GetSkinManager()->AddSkin(skin);


std::cout << "Done" << std::endl;
return 0;
}
