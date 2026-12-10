/*
 * RenderDevice.hpp
 *
 *  Created on: Apr 4, 2009
 *      Author: steini
 */

#ifndef RENDERDEVICE_HPP_
#define RENDERDEVICE_HPP_

#include <framework/types.h>
#include <framework/obj.h>

#include <iostream>
#include <vector>
#include <map>

#include <renderdevice/Skin.hpp>
#include <renderdevice/RenderModel.hpp>
#include <renderdevice/render/glString.h>
#include <renderdevice/model/model.h>
#include <renderdevice/model/rectangle.h>
#include <renderdevice/render/environment.h>
#include <framework/bsp.h>
#include <framework/object.h>

#include <math/include/matrix4.h>

#if DEBUG
    #include <fstream>
#endif


ALICE_BEGIN

enum class RenderDeviceType
{
    SDL,
    QT
};

class ModelManager;
class SkinManager;
class ShadderManager;
class FontEngine;

enum perspectiv_types{
    ALICE_PERSPECTIVE,
    ALICE_TWOD,
    ALICE_ORTHOGONAL,
    ALICE_3D, // keep for comp..
    ALICE_2D // keep for comp..
};

enum render_types{
	ALICE_TRIANGLES,
	ALICE_VERTEXARRAY
};

enum alice_lights{
    ALICE_LIGHT0 = 0,
    ALICE_LIGHT1 = 1,
    ALICE_LIGHT2 = 2,
    ALICE_MAX_LIGHTS
};

/** \brief a viewport

    x,y lower left corner.
**/
typedef struct a_viewport{
    int x;
    int y;
    int width;
    int height;
    float minZ;
    float maxZ;
}ALICE_VIEWPORT;

class RenderDevice{
public:
	virtual void SetSize(int w, int h) =0;
    static RenderDevice* Instance(RenderDeviceType type = RenderDeviceType::SDL);

	// init
	virtual void Init() = 0;
	virtual void InitSDL() = 0;
	virtual void InitGL() = 0;
	virtual void InitCg() = 0;
	virtual void InitStage(float FOV, ALICE_VIEWPORT *vp, int stage) = 0;

	virtual void Prepare2D() = 0;

	//Information
	virtual void PrintInfo() const= 0;
	virtual int GetPerspective() const = 0;
	virtual int Width() const = 0;
	virtual int Height() const = 0;

	virtual void BuildVBO(int id) = 0;

	// setup.
	virtual void SetPerspective(perspectiv_types p, const Matrix4 &mtx ) = 0;
	virtual void SetViewPort(ALICE_VIEWPORT *vp, int stage) = 0;
	virtual void SetViewPort(int stage) = 0;
	virtual bool SetView3D(const Vector3 &vcRight, const Vector3 &vcUp, const Vector3 &vcDir, const Vector3 &vcPoint) = 0;
	virtual bool SetViewLookAt(const Vector3 &vcPos, const Vector3 &vcPoint, const Vector3 &vcWorldUp) = 0;
	virtual void SetClippingPlanes(float near, float far) = 0;
	virtual bool SetMode(perspectiv_types mode, int stage) = 0;
	virtual bool Set2DcoordinateSystem() = 0;
	virtual void CalculatePerspectiveMatrix(float FOV, float aspect, Matrix4 *pMatrix) = 0;
	virtual void CalculateOrthographicMatrix(float left, float right, float top, float bottom,float zNear, float zFar, Matrix4 *pMatrix) = 0;

    virtual void SetLight(alice_lights l, const Vector3 &pos, const Material *mtl = NULL) = 0;
    virtual void SetEnvironment(const Bsp &bsp) = 0;

    virtual void UseShadowMap() = 0;
    virtual void DeactivateShadowMap() = 0;
	//render
	virtual void ActivateLight(alice_lights l) = 0;
	// Set methods for camera view.
	virtual void SetViewMatrix(const Matrix4 &mtx) = 0;
	virtual void SetCamera(const Matrix4 &orientation, const Vector3 &pos) = 0;

	virtual void BeginFrame() = 0;
	virtual void SetModelMatrix(const Matrix4 &mtx) = 0;
	virtual void DrawObject(int id) = 0;
	virtual void DrawEnvironment(const Vector3 &pos) = 0;
	virtual void DrawModel(Model *m) = 0;

	virtual void EndFrame() = 0;

	// render control
	virtual void PushMatrix() const = 0;
	virtual void MultMatrix(const Matrix4 &mtx) = 0;
	virtual void PopMatrix() const = 0;

	virtual ModelManager*   GetModelManager() const = 0;
	virtual SkinManager*    GetSkinManager() const = 0;
	virtual ShadderManager* GetShadderManager() const = 0;
	virtual FontEngine*     GetFontEngine() const = 0;

#if DEBUG
    virtual void DrawRay(const Ray &ray) const = 0;
    virtual void DrawRay(const Ray &ray, float L) const = 0;
#endif
protected:
	RenderDevice(){};

protected:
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

protected:
	static RenderDevice *m_instance;

	ModelManager *m_modelmanager;
	SkinManager *m_skinmanager;
	ShadderManager * m_shaddermanager;
	FontEngine *m_fontengine;
};


#include <renderdevice/Device.h>

class ModelManager{
public:
	ModelManager();
	~ModelManager();

	int AddModel(const RenderModel &rendermodel);
	int AddModel(const char *Filename);
	int AddModel(const Obj &obj);
	//int AddModel(const Object *object, const Bitfields &properties);
	int AddModel(const ObjectScene *object);
	RenderModel GetModel(int id);
	ObjectDrawable* GetObject(int id);

private:
    int LoadObj(const char *filename);
	std::vector<RenderModel> m_models; // keep a while, for comp.
	std::vector<ObjectDrawable*> m_objects;
};

class SkinManager{
public:
	SkinManager();
	~SkinManager();

	int AddSkin(const Skin &skin);
	const Skin& GetSkin(int id) const;
    int AddMaterial(const Material& mtl);
    const Material& GetMaterial(int id) const;
    int LoadTexture(const char *filename);
    int GetTextureID(const std::string &filename);

    void PrintSkinInfo(int id);

private:
	std::vector<Skin> m_skins;
	std::vector<Material> m_materials;
	std::map<std::string, unsigned int> m_texture;
#if DEBUG
    std::fstream m_log;
#endif

private:
    int LoadImage(void *image);
};


class ShadderManager{
    public:
        virtual void LoadFile(const char *filename) = 0;

};


class FontEngine{
    public:
        FontEngine();
        ~FontEngine();

        void InsertString(const char *str, Vec2 pos, float lifetime, int viewport = -1);
        void WriteNumber( int number, Vec2 pos);

    private:

};

ALICE_END

#endif /* RENDERDEVICE_HPP_ */
