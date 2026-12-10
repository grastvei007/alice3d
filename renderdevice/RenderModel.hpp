/*
 * RenderModel.hpp
 *
 *  Created on: Apr 4, 2009
 *      Author: steini
 */

#ifndef RENDERMODEL_HPP_
#define RENDERMODEL_HPP_

#include <alice/types.h>
#include <alice/obj.h>
#include <alice/renderdevice/render/renderPolygon.h>
#include <alice/renderdevice/render/shadowvolume.h>
#include <alice/renderdevice/render/light.h>
#include <alice/Bitfields.h>
#include <fstream>


#include <string>

ALICE_BEGIN

class RenderMesh;

// render properties
static const unsigned int SHADOW_CASTER = 1;


/** \class RenderModel
    \brief A render model holds information about an object to be rendered.



**/
class RenderModel{
public:
    friend class ShadowVolume;
	RenderModel(const char *name = "(null)");
	RenderModel(const Obj &obj);
	RenderModel(const RenderModel &rm);
	~RenderModel();

	void SetName(const char *name);

	void SetMeshes(int number);
	void SetProperty(Bitfields &prop);
	void SetProperty(unsigned int prop);
	void AddMesh(const int *indice, int numIndices, int skinID);

	void AddMesh(const int *va, const int *vt, const int *vn, int numV, int numT, int numN );
	void AddMesh(const int *va, const int *vt, const int *vn, int numV, int numT, int numN, int skinID );

	int 	GetNumberMeshes() const;
	const RenderMesh& GetMesh(size_t id) const;
	const float* GetVertexArray() const;
	RenderPolygon** GetPolygonList();

	ShadowVolume GetShadowVolume( const Light &light);

	friend std::fstream& operator << (std::fstream &out, const RenderModel &rm);
	friend std::ostream& operator << (std::ostream &out, const RenderModel &rm);
private:
    void PrepareProperty(const Bitfields &b);
    void PrepareProperty(unsigned int b);
    void CalculateNeigbourMap();
    Bitfields   m_properties;
    std::string m_objectName;

	RenderMesh **m_meshes;
	size_t m_numMeshes;

	// stuff for new model..
	RenderPolygon **m_polygons;
	size_t m_numPolygons;

	// this is going to be a vertexarray.
	float *m_vertices;
	int m_numVertices;


};

class RenderMesh{
public:
	RenderMesh();
	RenderMesh(const RenderMesh& rm);
	~RenderMesh();


	void SetSkinID(int id);

    void Set(const int *indice, int numIndice, int skinID);

    const int* GetIndices() const;
	int GetNumIndices() const;
	int GetSkinId() const;

    friend std::ostream& operator<< (std::ostream& out, const RenderMesh &m);
private:
	int m_idSkin;
	/*int *m_indicesV;
	int *m_indicesT;
	int *m_indicesN;


	int m_numV, m_numT, m_numN;*/


	int *m_indices;
	int m_nIndices;

};
ALICE_END
#endif /* RENDERMODEL_HPP_ */
