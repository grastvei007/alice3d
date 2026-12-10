/*
 * =====================================================================================
 *
 *       Filename:  Device_extensions.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  07/26/2009 03:12:50 PM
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

void Device::SetupVBO(){
    std::cout << "VBO    - ";
    if(IsExtensionSupported("GL_ARB_vertex_buffer_object") ){
        m_VBOsupport = true;

        glBindBufferARB = (PFNGLBINDBUFFERARBPROC)SDL_GL_GetProcAddress("glBindBufferARB");
        glDeleteBuffersARB = (PFNGLDELETEBUFFERSARBPROC)SDL_GL_GetProcAddress("glDeleteBuffersARB");
        glGenBuffersARB = (PFNGLGENBUFFERSARBPROC)SDL_GL_GetProcAddress("glGenBuffersARB");
        glIsBufferARB = (PFNGLISBUFFERARBPROC)SDL_GL_GetProcAddress("glIsBufferARB");
        glBufferDataARB = (PFNGLBUFFERDATAARBPROC)SDL_GL_GetProcAddress("glBufferDataARB");
        glBufferSubDataARB = (PFNGLBUFFERSUBDATAARBPROC)SDL_GL_GetProcAddress("glBufferSubDataARB");
        glGetBufferSubDataARB = (PFNGLGETBUFFERSUBDATAARBPROC)SDL_GL_GetProcAddress("");
        glMapBufferARB = (PFNGLMAPBUFFERARBPROC)SDL_GL_GetProcAddress("glGetBufferSubDataARB");
        glUnmapBufferARB = (PFNGLUNMAPBUFFERARBPROC)SDL_GL_GetProcAddress("glUnmapBufferARB");
        glGetBufferParameterivARB = (PFNGLGETBUFFERPARAMETERIVARBPROC)SDL_GL_GetProcAddress("glGetBufferParameterivARB");
        glGetBufferPointervARB = (PFNGLGETBUFFERPOINTERVARBPROC)SDL_GL_GetProcAddress("glGetBufferPointervARB");
        std::cout << "Yes" << std::endl;
    }else{
        std::cout << "VBO not supported" << std::endl;
        m_VBOsupport = false;
        glBindBufferARB = NULL;
        glDeleteBuffersARB = NULL;
        glGenBuffersARB = NULL;
        glIsBufferARB = NULL;
        glBufferDataARB = NULL;
        glBufferSubDataARB = NULL;
        glGetBufferSubDataARB = NULL;
        glMapBufferARB = NULL;
        glUnmapBufferARB = NULL;
        glGetBufferParameterivARB = NULL;
        glGetBufferPointervARB = NULL;
        std::cout << "No" << std::endl;
    }
}


void Device::SetupFBO(){
    if(IsExtensionSupported("GL_EXT_framebuffer_object") ){
        m_useFBO = true;
        glIsRenderbufferEXT = (PFNGLISRENDERBUFFEREXTPROC)SDL_GL_GetProcAddress("glIsRenderbufferEXT");
        glBindRenderbufferEXT  =     (PFNGLBINDRENDERBUFFEREXTPROC)SDL_GL_GetProcAddress("glBindRenderbufferEXT");
        glDeleteRenderbuffersEXT =  (PFNGLDELETERENDERBUFFERSEXTPROC)SDL_GL_GetProcAddress("glDeleteRenderbuffersEXT");
        glGenRenderbuffersEXT =       (PFNGLGENRENDERBUFFERSEXTPROC)SDL_GL_GetProcAddress("glGenRenderbuffersEXT");
        glRenderbufferStorageEXT =   (PFNGLRENDERBUFFERSTORAGEEXTPROC)SDL_GL_GetProcAddress("glRenderbufferStorageEXT");

        glGetRenderbufferParameterivEXT = (PFNGLGETRENDERBUFFERPARAMETERIVEXTPROC)SDL_GL_GetProcAddress("glGetRenderbufferParameterivEXT");
        glIsFramebufferEXT = (PFNGLISFRAMEBUFFEREXTPROC)SDL_GL_GetProcAddress("glIsFramebufferEXT");
        glBindFramebufferEXT = (PFNGLBINDFRAMEBUFFEREXTPROC)SDL_GL_GetProcAddress("glBindFramebufferEXT");
        glDeleteFramebuffersEXT = (PFNGLDELETEFRAMEBUFFERSEXTPROC)SDL_GL_GetProcAddress("glDeleteFramebuffersEXT");
        glGenFramebuffersEXT = (PFNGLGENFRAMEBUFFERSEXTPROC)SDL_GL_GetProcAddress("glGenFramebuffersEXT");

        glCheckFramebufferStatusEXT = (PFNGLCHECKFRAMEBUFFERSTATUSEXTPROC)SDL_GL_GetProcAddress("glCheckFramebufferStatusEXT");
        glFramebufferTexture1DEXT = (PFNGLFRAMEBUFFERTEXTURE1DEXTPROC)SDL_GL_GetProcAddress("glFramebufferTexture1DEXT");
        glFramebufferTexture2DEXT = (PFNGLFRAMEBUFFERTEXTURE2DEXTPROC)SDL_GL_GetProcAddress("glFramebufferTexture2DEXT");
        glFramebufferTexture3DEXT = (PFNGLFRAMEBUFFERTEXTURE3DEXTPROC)SDL_GL_GetProcAddress("glFramebufferTexture3DEXT");
        glFramebufferRenderbufferEXT = (PFNGLFRAMEBUFFERRENDERBUFFEREXTPROC)SDL_GL_GetProcAddress("glFramebufferRenderbufferEXT");
        glGetFramebufferAttachmentParameterivEXT = (PFNGLGETFRAMEBUFFERATTACHMENTPARAMETERIVEXTPROC)SDL_GL_GetProcAddress("glGetFramebufferAttachmentParameterivEXT");
        glGenerateMipmapEXT = (PFNGLGENERATEMIPMAPEXTPROC)SDL_GL_GetProcAddress("glGenerateMipmapEXT");
    }else{
        m_useFBO = false;
        std::cout << "Framebuffer objects not suported" << std::endl;
        glIsRenderbufferEXT = NULL;
        glBindRenderbufferEXT  = NULL;
        glDeleteRenderbuffersEXT = NULL;
        glGenRenderbuffersEXT = NULL;
        glRenderbufferStorageEXT = NULL;

        glGetRenderbufferParameterivEXT = NULL;
        glIsFramebufferEXT = NULL;
        glBindFramebufferEXT = NULL;
        glDeleteFramebuffersEXT = NULL;
        glGenFramebuffersEXT = NULL;

        glCheckFramebufferStatusEXT = NULL;
        glFramebufferTexture1DEXT = NULL;
        glFramebufferTexture2DEXT = NULL;
        glFramebufferTexture3DEXT = NULL;
        glFramebufferRenderbufferEXT = NULL;
        glGetFramebufferAttachmentParameterivEXT = NULL;
        glGenerateMipmapEXT = NULL;
    }
    if(m_useFBO)
        std::cout << "FBO    - yes " << std::endl;
    else
        std::cout << "FBO    - no" << std::endl;

}


ALICE_END
