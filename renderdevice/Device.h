/*
 * Device.h
 *
 *  Created on: Apr 4, 2009
 *      Author: steini
 */

#ifndef DEVICE_H_
#define DEVICE_H_
#include <framework/types.h>

#include <renderdevice/RenderDevice.hpp>
#include <renderdevice/model/rectangle.h>
#include <SDL/SDL.h>
#include <GL/gl.h>
#include <GL/glu.h>
//#include <Cg/cg.h>
//#include <Cg/cgGL.h>
#include <renderdevice/RenderModel.hpp>
#include <renderdevice/render/environment.h>
#include <framework/camera.h>
//#define USE_SHADDER 1

ALICE_BEGIN



class Light;

enum transform_type{
    OGL_PROJECTION,
    OGL_VIEW
};

class Device : public RenderDevice {
	friend class RenderDevice;
public:

	virtual ~Device();
	void SetSize(int w, int h);

	//initialization.
	void Init();
	void InitSDL();
	void InitGL();
	void InitCg();
	void InitStage(float FOV, ALICE_VIEWPORT *vp, int stage);
	//void InitShadder();

	void Prepare2D();

	//information
	void PrintInfo() const;
	int GetPerspective() const;
	int Width() const;
	int Height() const;

	void BuildVBO(int id);

	//setup
	void SetPerspective(perspectiv_types p, const Matrix4 &mtx);
	void SetViewPort(ALICE_VIEWPORT *vp, int stage);
	void SetViewPort(int stage);
	bool SetView3D(const Vector3 &vcRight, const Vector3 &vcUp, const Vector3 &vcDir, const Vector3 &vcPoint);
	bool SetViewLookAt(const Vector3 &vcPos, const Vector3 &vcPoint, const Vector3 &vcWorldUp);
	void SetClippingPlanes(float near, float far);
	bool SetMode(perspectiv_types mode, int stage);
	bool Set2DcoordinateSystem();
	void CalculatePerspectiveMatrix(float FOV, float aspect, Matrix4 *pMatrix);
	void CalculateOrthographicMatrix(float left, float right, float top, float bottom,float zNear, float zFar, Matrix4 *pMatrix);

	void SetLight(alice_lights l, const Vector3 &pos, const Material *mtl = NULL);
	void SetEnvironment(const Bsp &bsp);

	void UseShadowMap();
	void DeactivateShadowMap();

	// extensions
	bool IsExtensionSupported(const char *extension);

	//render.

	void ActivateLight(alice_lights l);
	void SetViewMatrix(const Matrix4 &mtx);
	void SetCamera(const Matrix4 &orientation, const Vector3 &pos);
    Camera& camera();
	void BeginFrame();
	void SetModelMatrix(const Matrix4 &mtx);
	void DrawObject(int id);
	void DrawEnvironment(const Vector3 &pos);
	void DrawModel(Model *m);
	void EndFrame();

    void renderFrame() override;

	// render controll
    void PushMatrix() const;
	void MultMatrix(const Matrix4 &mtx);
	void PopMatrix() const;

	ModelManager* GetModelManager() const;
	SkinManager* GetSkinManager() const;
	ShadderManager* GetShadderManager() const;
	FontEngine*     GetFontEngine() const;

#if DEBUG
    void DrawRay(const Ray &ray) const;
    void DrawRay(const Ray &ray, float L) const;
#endif
protected:
	void DrawObjectTriangle(int id);
	void DrawMesh(const RenderMesh &mesh) const;
	void DrawRectangle2D(Rectangle2D *r);
	void DrawCube(ObjectDrawable *cube);
	void DrawMD2(ObjectDrawable *md2);

	void BindSkin(const Skin &skin) const;
	void BindSkin(int id) const;
	void ReleaseSkin(const Skin &skin) const;
	void ReleaseSkin(int id) const;

	void DrawObjectVertexArray(int id);
    Device(RenderDeviceType type);
	SDL_Surface *surface;

protected:
    void CalcViewProjMatrix();
    void CalcWorldViewProjMatrix();
   // bool SetViewPort(ALICE_VIEWPORT *vp);
    bool SetTransform(transform_type type, const Matrix4 &mtx);

    bool PrepareShadowMap();
    // extensions.
    void SetupVBO();
    void SetupFBO();

private:
    ALICE_VIEWPORT m_vp[4];
    // putting in more matrix stuff.
    Matrix4 m_view2D;
    Matrix4 m_view3D;
    Matrix4 m_proj2D;
    Matrix4 m_projP[4]; // perspective
    Matrix4 m_projO[4]; // orto
    Matrix4 m_world;
    Matrix4 m_viewProj; // combo 3D
    Matrix4 m_worldViewProj; // combo 3D

    int m_stage; // render stage 0-3
    int m_width;
    int m_height;
    float m_near;
    float m_far;
    bool m_running;
    perspectiv_types m_mode;

    Matrix4 m_viewmatrix;
    Matrix4 m_modelMatrix;

    // 2D
    Matrix4 m_projection2D;

    render_types m_rendermode;
    perspectiv_types m_perspective;

    Camera camera_{m_view3D};
    bool m_lightON;
    bool m_useFBO;
    bool m_VBOsupport;
    bool m_bUseShadder;
    alice_lights m_currentLight;
    int m_nLights;
    Light **m_lights;

    unsigned int m_shadowmapID;
    unsigned int m_shadowmapFBOid;
    unsigned int m_shadowmapRBOid;
    bool m_useShadowMap;
    Environment *m_environment;

    std::vector< std::string > m_extensions;
    std::string m_vendor;
    std::string m_renderer;
    std::string m_version;

    // extensions

    // VBO
    PFNGLBINDBUFFERARBPROC	                            glBindBufferARB;
    PFNGLDELETEBUFFERSARBPROC                           glDeleteBuffersARB;
    PFNGLGENBUFFERSARBPROC                              glGenBuffersARB;
    PFNGLISBUFFERARBPROC                                glIsBufferARB;
    PFNGLBUFFERDATAARBPROC                              glBufferDataARB;
    PFNGLBUFFERSUBDATAARBPROC                           glBufferSubDataARB;
    PFNGLGETBUFFERSUBDATAARBPROC                        glGetBufferSubDataARB;
    PFNGLMAPBUFFERARBPROC                               glMapBufferARB;
    PFNGLUNMAPBUFFERARBPROC                             glUnmapBufferARB;
    PFNGLGETBUFFERPARAMETERIVARBPROC                    glGetBufferParameterivARB;
    PFNGLGETBUFFERPOINTERVARBPROC                       glGetBufferPointervARB;

    // FBO
    PFNGLISRENDERBUFFEREXTPROC							glIsRenderbufferEXT;
    PFNGLBINDRENDERBUFFEREXTPROC						glBindRenderbufferEXT;
    PFNGLDELETERENDERBUFFERSEXTPROC						glDeleteRenderbuffersEXT;
    PFNGLGENRENDERBUFFERSEXTPROC						glGenRenderbuffersEXT;
    PFNGLRENDERBUFFERSTORAGEEXTPROC						glRenderbufferStorageEXT;

    PFNGLGETRENDERBUFFERPARAMETERIVEXTPROC				glGetRenderbufferParameterivEXT;
    PFNGLISFRAMEBUFFEREXTPROC							glIsFramebufferEXT;
    PFNGLBINDFRAMEBUFFEREXTPROC							glBindFramebufferEXT;
    PFNGLDELETEFRAMEBUFFERSEXTPROC						glDeleteFramebuffersEXT;
    PFNGLGENFRAMEBUFFERSEXTPROC							glGenFramebuffersEXT;

    PFNGLCHECKFRAMEBUFFERSTATUSEXTPROC					glCheckFramebufferStatusEXT;
    PFNGLFRAMEBUFFERTEXTURE1DEXTPROC					glFramebufferTexture1DEXT;
    PFNGLFRAMEBUFFERTEXTURE2DEXTPROC					glFramebufferTexture2DEXT;
    PFNGLFRAMEBUFFERTEXTURE3DEXTPROC					glFramebufferTexture3DEXT;
    PFNGLFRAMEBUFFERRENDERBUFFEREXTPROC					glFramebufferRenderbufferEXT;
    PFNGLGETFRAMEBUFFERATTACHMENTPARAMETERIVEXTPROC		glGetFramebufferAttachmentParameterivEXT;
    PFNGLGENERATEMIPMAPEXTPROC							glGenerateMipmapEXT;
};


ALICE_END


#endif /* DEVICE_H_ */
