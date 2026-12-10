/*
 * =====================================================================================
 *
 *       Filename:  Device_shadow.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  12/30/2010 07:26:37 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#include <alice/renderdevice/Device.h>

ALICE_BEGIN

/** \brief Activate the usage of shadow map in rendering.

**/
void Device::UseShadowMap(){
    if( PrepareShadowMap() ){
        m_useShadowMap = true;
    }else{
        m_useShadowMap = false;
    }
}

/** \brief Deactivate the use of shadow map in rendering.

**/
void Device::DeactivateShadowMap(){
    m_useShadowMap = false;
}


/** \breif Prepare the shadow map.

    This creates a texture image, with the size of the current rennder window.
    The texture can be used with the id stored in m_shadowmapID.

**/
bool Device::PrepareShadowMap(){
    // create a texture object
    glGenTextures(1, &m_shadowmapID);
    glBindTexture(GL_TEXTURE_2D, m_shadowmapID);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_GENERATE_MIPMAP, GL_TRUE);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, m_width, m_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, 0);

    // if the graphic adapter supports fbo, use it.
    if( m_useFBO ){
        glGenFramebuffersEXT(1, &m_shadowmapFBOid);
        glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, m_shadowmapFBOid);

        // create a renderbuffer object to store depth info
        // NOTE: A depth renderable image should be attached the FBO for depth test.
        // If we don't attach a depth renderable image to the FBO, then
        // the rendering output will be corrupted because of missing depth test.
        // If you also need stencil test for your rendering, then you must
        // attach additional image to the stencil attachement point, too.
        glGenRenderbuffersEXT(1, &m_shadowmapRBOid);
        glBindRenderbufferEXT(GL_RENDERBUFFER_EXT, m_shadowmapRBOid);
        glRenderbufferStorageEXT(GL_RENDERBUFFER_EXT, GL_DEPTH_COMPONENT, m_width, m_height);
        glBindRenderbufferEXT(GL_RENDERBUFFER_EXT, 0);

        // attach a texture to FBO color attachement point
        glFramebufferTexture2DEXT(GL_FRAMEBUFFER_EXT, GL_COLOR_ATTACHMENT0_EXT, GL_TEXTURE_2D, m_shadowmapID, 0);

        // attach a renderbuffer to depth attachment point
        glFramebufferRenderbufferEXT(GL_FRAMEBUFFER_EXT, GL_DEPTH_ATTACHMENT_EXT, GL_RENDERBUFFER_EXT, m_shadowmapRBOid);

        glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, 0);


    }

    return true;
}

ALICE_END
