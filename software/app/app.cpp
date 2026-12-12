#include "app.h"

#include <QApplication>
#include <QSurfaceFormat>
#include <cstdlib>
#include <string>
#include <iostream>
#include <math/include/matrix4.h>
#include <renderdevice/Skin.hpp>
#include <framework/MD2.h>
#include <renderdevice/modelmanager.h>
#include <framework/heightmap.h>

static void NormalizeDataDirEnv(){
    // The alice libraries build asset paths as getenv("ALICE_DATADIR") + relative
    // path (see framework/bsp.cpp, framework/MD2.cpp, renderdevice/SkinManager.cpp,
    // renderdevice/image/bmp.cpp, framework/filename.cpp), so the env var MUST end
    // with a '/'. Normalize it once here instead of patching every loader.
    const char *datadir = getenv("ALICE_DATADIR");
    if(!datadir){
        std::cerr << "warning: ALICE_DATADIR is not set; asset paths will be relative" << std::endl;
        return;
    }
    std::string dir(datadir);
    if(dir.back() != '/'){
        dir += '/';
        setenv("ALICE_DATADIR", dir.c_str(), 1);
    }
}

App::App(int argc, char *argv[]) : QApplication(argc, argv),
    bsp_("dade_rage/dAde_rage.bsp")
{
    NormalizeDataDirEnv();
    // The alice renderdevice library (Device_render.cpp, renderBsp.cpp, ...)
    // is written entirely against the legacy fixed-function pipeline:
    // glMatrixMode/glLoadMatrixf/glMultMatrixf, glEnableClientState,
    // GL_TEXTURE_2D, GL_LIGHTING, glFrontFace(GL_CW), ...
    // A core-profile context (3.3+) removes the fixed-function pipeline, so
    // every draw call becomes a GL_INVALID_OPERATION no-op and nothing is
    // rendered. Request a compatibility profile instead so the legacy GL
    // calls used by the renderdevice are valid.
    QSurfaceFormat format;
    format.setProfile(QSurfaceFormat::CompatibilityProfile);
    format.setDepthBufferSize(24);
    format.setSamples(4);
    QSurfaceFormat::setDefaultFormat(format);

    /*alice::engine::Engine widget;
    widget.resize(800, 600);               // SCR_WIDTH x SCR_HEIGHT from triangle.cpp
    widget.setWindowTitle("Alice3D - Qt");
    widget.show();*/
    mainWindow_.resize(1024, 800);
    mainWindow_.show();

    LoadScene();
}

void App::LoadScene()
{
    alice::HeightMap hm("heightmap/iceland_heightmap.png");

    //renderDevice_.SetEnvironment(bsp_);
    renderDevice_.setEnvironment(hm);

    /*alice::Skin skin;
    skin.AddTexture( alice::ALICE_TEXTURE2D, "q2mdl-smoon/Ctf_b.jpg");
    int skinid = renderDevice_.GetSkinManager()->AddSkin( skin );
    alice::MD2 md2;
    md2.Load("q2mdl-smoon/tris.md2");
    int id = renderDevice_.GetModelManager().AddModel( md2 );
    md2.SetRenderId( id );
    alice::ObjectDrawable *o = renderDevice_.GetModelManager().GetObject( id );
    o->SetSkinId( skinid );

    //md2.SetRotation(0, 1.54,0);
    md2.SetPosition(315, 200, 350);
    md2.SetRotationSpeedZ(1.0);
    renderDevice_.addObjectToScene(md2);*/


}
