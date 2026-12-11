/*
 * Device.cpp
 *
 *  Created on: Apr 4, 2009
 *      Author: steini
 */

#include "renderdevice/Device.h"
#include <math/include/matrix4.h>
#include <renderdevice/modelmanager.h>

//#include "cg/Shadder.h"
#include <renderdevice/render/light.h>



ALICE_BEGIN

Device::Device(RenderDeviceType type) {
	// TODO Auto-generated constructor stub
	m_modelmanager = new ModelManager();
	m_skinmanager = new SkinManager();
	m_fontengine = NULL;
	//m_shaddermanager = new Shadder();
	m_rendermode = ALICE_TRIANGLES;

	m_viewmatrix.Identity();
    m_modelMatrix.Identity();
    m_view2D.Identity();
    m_projection2D.Identity();

    Init();
    m_lightON = false;
    m_bUseShadder = false;
    m_running = false;
    m_nLights = 0;
    m_lights = NULL;
    m_stage = 0;
    m_useFBO = false;
    m_environment = NULL;

   // InitShadder();
    if(type == RenderDeviceType::SDL)
    {
        InitSDL();
    }
    else if(type == RenderDeviceType::QT)
    {

    }
   InitGL();
   InitCg();
}

Device::~Device() {
	if(m_modelmanager) delete m_modelmanager;
	if(m_skinmanager) delete m_skinmanager;
	if(m_environment) delete m_environment;

	if(m_lights){
        for(int i=0; i<ALICE_MAX_LIGHTS; i++){
            if(m_lights[i] ) delete m_lights[i];
        }
        delete m_lights;
	}

    // clean up shadow map.
	if( m_useShadowMap){
        glDeleteTextures(1, &m_shadowmapID);

        // clean up FBO, RBO for shadow map
        if(m_useFBO)
        {
            glDeleteFramebuffersEXT(1, &m_shadowmapFBOid);
            glDeleteRenderbuffersEXT(1, &m_shadowmapRBOid);
        }
	}
}

void Device::SetSize(int w, int h){

}

ModelManager* Device::GetModelManager() const{
	return m_modelmanager;
}

SkinManager* Device::GetSkinManager() const{
    return m_skinmanager;
}

ShadderManager* Device::GetShadderManager() const{
    return m_shaddermanager;
}

FontEngine* Device::GetFontEngine() const{
    return m_fontengine;
}

/** \brief Set a viewport for the renderdevice.

**/
void Device::SetViewPort(ALICE_VIEWPORT *vp, int stage){
    if(!vp) return;
    m_vp[stage].x = vp->x;
    m_vp[stage].y = vp->y;
    m_vp[stage].width = vp->width;
    m_vp[stage].height = vp->height;
    m_vp[stage].minZ = vp->minZ;
    m_vp[stage].maxZ = vp->maxZ;

}


/** Avtivate a viewport.

**/
void Device::SetViewPort(int stage){
    glViewport(m_vp[stage].x, m_vp[stage].y, m_vp[stage].width, m_vp[stage].height);
}

bool Device::SetTransform(transform_type type, const Matrix4 &mtx){
    switch(type){
        case OGL_PROJECTION :
            glMatrixMode(GL_PROJECTION);
            glLoadIdentity();
            glMultMatrixf(mtx.toArray() );
            break;
        case OGL_VIEW :
            m_world = mtx;
            break;
        default :
            return false;
            break;
    }
    return true;
}
ALICE_END
