/*
 * Device.h
 *
 *  Created on: Apr 4, 2009
 *      Author: steini
 */

#ifndef DEVICE_H_
#define DEVICE_H_
#include <vector>
#include <framework/types.h>

#include <renderdevice/RenderDevice.hpp>
#include <renderdevice/modelmanager.h>
#include <framework/object.h>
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
    void SetSize(int w, int h) override;

	//initialization.
    void Init() override;
    void InitSDL() override;
    void InitGL() override;
    void InitCg() override;
    void InitStage(float FOV, ALICE_VIEWPORT *vp, int stage) override;
	//void InitShadder();

    void Prepare2D() override;

	//information
    void PrintInfo() const override;
    int GetPerspective() const override;
    int Width() const override;
    int Height() const override;

    void BuildVBO(int id) override;

	//setup
    void SetPerspective(perspectiv_types p, const Matrix4 &mtx) override;
    void SetViewPort(ALICE_VIEWPORT *vp, int stage) override;
    void SetViewPort(int stage) override;
    bool SetView3D(const Vector3 &vcRight, const Vector3 &vcUp, const Vector3 &vcDir, const Vector3 &vcPoint) override;
    bool SetViewLookAt(const Vector3 &vcPos, const Vector3 &vcPoint, const Vector3 &vcWorldUp) override;
    void SetClippingPlanes(float near, float far) override;
    bool SetMode(perspectiv_types mode, int stage) override;
    bool Set2DcoordinateSystem() override;
    void CalculatePerspectiveMatrix(float FOV, float aspect, Matrix4 *pMatrix) override;
    void CalculateOrthographicMatrix(float left, float right, float top, float bottom,float zNear, float zFar, Matrix4 *pMatrix) override;

    void SetLight(alice_lights l, const Vector3 &pos, const Material *mtl = NULL) override;
    void SetEnvironment(const Bsp &bsp) override;
    void setEnvironment(const HeightMap& heightMap) override;

    void UseShadowMap() override;
    void DeactivateShadowMap() override;

	// extensions
	bool IsExtensionSupported(const char *extension);

	//render.

    void ActivateLight(alice_lights l) override;
    void SetViewMatrix(const Matrix4 &mtx) override;
    void SetCamera(const Matrix4 &orientation, const Vector3 &pos) override;
    Camera& camera() override;
    void BeginFrame() override;
    void SetModelMatrix(const Matrix4 &mtx) override;
    void DrawObject(int id) override;
    void DrawEnvironment(const Vector3 &pos) override;
    void DrawModel(Model *m) override;
    void EndFrame() override;

    void renderFrame() override;

	// render controll
    void PushMatrix() const override;
    void MultMatrix(const Matrix4 &mtx) override;
    void PopMatrix() const override;

    ModelManager& GetModelManager() override;
    SkinManager* GetSkinManager() const override;
    ShadderManager* GetShadderManager() const override;
    FontEngine*     GetFontEngine() const override;

    void addObjectToScene(ObjectScene &object) override;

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

    std::vector<ObjectScene> scene_;

    std::vector< std::string > m_extensions;
    std::string m_vendor;
    std::string m_renderer;
    std::string m_version;

    ModelManager m_modelmanager;
    SkinManager *m_skinmanager;
    ShadderManager * m_shaddermanager;
    FontEngine *m_fontengine;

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
