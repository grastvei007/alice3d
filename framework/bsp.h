/*
 * =====================================================================================
 *
 *       Filename:  bsp.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  12/13/2010 07:33:05 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef BSP_H
#define BSP_H

#include <framework/types.h>
#include <string>

#include <framework/bspheaders.h>
#include <framework/bsp_objects.h>
#include <math/include/plane.h>
#include <math/include/ray.h>
#include <math/include/math.h>
#include <vector>


ALICE_BEGIN

enum FaceType{
	FACE_POLYGON,
	FACE_PATCH,
	FACE_MESH,
	FACE_BILLBOARD
};

class Face;

/** \brief Loading container for bsp map files.

    This class can be used to load a bsp file similar to the
    Quake 3 maps.


**/

class Bsp{
    public:
       // Bsp(){;}
        Bsp(const std::string &filename);
        Bsp(const Bsp &bsp);
        virtual ~Bsp();

        bool Load(const std::string &Filename);

        bool Collide(const Ray &ray, float L);
        Vector3 TraceCollide(const Ray &ray, float L);
        const Vector3& GetPointOfCollision() const;
    protected:
        bool Validate(Q3MAPHEADER &header);

        void readEntities(std::ifstream &file);
        void readVertex(std::ifstream &file);
        void readLeafs(std::ifstream &file);

		void readFace(std::ifstream &file);
		void readTextures(std::ifstream &file);
		void readPlanes(std::ifstream &file);
		void readNodes(std::ifstream &file);
		void readLeafFaces(std::ifstream &file);
		void readLeafBrush(std::ifstream &file);
		void readModels(std::ifstream &file);
		void readBrushes(std::ifstream &file);
		void readBrushSide(std::ifstream &file);
		void readMeshverts(std::ifstream &file);
		void readEffects(std::ifstream &file);
		void readLightmap(std::ifstream &file);
		void readLightvol(std::ifstream &file);
		void readVisdata(std::ifstream &file);

		std::vector<Q3MAPvertex> vertices;
		std::vector<Q3MAPface> faces;
		std::vector<Q3MAPtexture> textures;
		std::vector<Q3MAPplane> planes;
		std::vector<Q3MAPleafface> leaffaces;
		std::vector<Q3MAPleaf> leafs;
		std::vector<Q3MAPnode> nodes;
		std::vector<Q3MAPmodel> models;
		std::vector<Q3MAPleafbrush> leafbrushes;
		//std::vector<Q3MAPbrush> brushes;
		std::vector<Q3MAPbrushside> brushsides;
		std::vector<Q3MAPmeshvert> meshverts;
		std::vector<Q3MAPeffect> effects;
		std::vector<Q3MAPlightmap> lightmaps;
		std::vector<Q3MAPlightvol> lightvols;

		std::vector<Face> mapfaces;
		std::vector<Plane> planeArray;
		std::vector<BspNode> m_nodes;
		std::vector<BspBrush> m_brushes;
		std::vector<BspLeaf> m_leafs;



        Q3MAPHEADER m_header;
        Q3MAPvisdata visdata;
        Q3MAPentities m_entities;
        bool m_loaded;

    private: // collision detection.
        Vector3 Trace(const Vector3 &startpos, const Vector3 &endpos);
        void CheckNode(int nodeID, Vector3 start, Vector3 end, float fraction_start, float fraction_end);
        void CheckBrush(const BspBrush &brush, const Vector3 &startpos, const Vector3 &endpos);
        Vector3 m_world;
        Vector3 m_endpos;
        Vector3 m_collisionNormal;
        float   m_fraction;
        bool    m_startOut;
        bool    m_AllSolid;
};

class Face{
  //  friend class Bsp;
    public:
        Face();
        ~Face();
        Face(const Face &face);

//protected:
    int textureID; ///< texture index loaded id. (OpenGL id)
    int textureIndex; ///< texture index in texture list.
    int effect; ///< Id in effect list.
    FaceType facetype; ///< Face type used for rendering.
    int firstVertex; ///< index to first vertex in vertex list.
    int numVertex; ///< Number Of Vertexes
    int firstMesh; ///< Index to first mesh.
    int numMesh;	///< Number of Meshes.
    int lightmap;
    int lightmapStart[2];
    int lightmapSize[2];
    float lightmapOrigin[3];
    float lightmapVectors[2][3];
    Vector3 vcNormal; ///< Face Normal.
    int size[2];
};

ALICE_END

#endif

