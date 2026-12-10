/*
 * =====================================================================================
 *
 *       Filename:  bspheaders.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  12/13/2010 07:48:24 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#ifndef BSP_HEADERS_H
#define BSP_HEADERS_HPP

#define PACK	__attribute__((packed))


/** \struct Q3MAPdirentry
 * \brief describe offset and lengt for a lump in
 * a quake 3 bsp file.
 * */
struct Q3MAPdirentry{
	int offset;
	int length;
} PACK;

/** \struct Q3MAPentities
 * \brief entetis for a quake 3 map
 * */
struct Q3MAPentities{
	int size;
	char *buffer;
} PACK;

/** \struct Q3MAPtexture
 * \brief hold information about a texture.
 * */
struct Q3MAPtexture{
	char name[64]; /** <\brief Texture name */
	int flags;
	int contents;
} PACK;

/** \struct Q3MAPplane
 * \breif describe a plane.
 * */
struct Q3MAPplane{
	float normal[3]; /** <\brief plane normal x=0, y=1, z=2 */
	float distance; /** <\brief distance from origo along the normal. */
} PACK;

/** \struct Q3MAPnode
 * \brief holds information about a bsp node.
 * */
struct Q3MAPnode{
	int plane; /** <\brief plane index in plane list. */
	int children[2]; /** <\brief indexes to children nodes if index < 0 it is a leaf. */
	int mins[3]; /** <\brief  bounding box min coordinates */
	int maxs[3]; /** <\brief bounding box max coord. */
} PACK;

/** struct Q3MAPleaf
 * \brief Description about a bsp-tree leaf node.
 * */
struct Q3MAPleaf{
	int cluster; /**< \brief if cluster is negative, the leaf is outside the map or invalid. */
	int area; /**< \brief Areaportal area. */
	int mins[3]; /**< \brief Bounding box min coordinates. */
	int maxs[3]; /**< \brief Bounding bod max coordinates. */
	int leafface; /**< \brief Index to first leafface. */
	int numFaces; /**< \brief Number of leaffaces. */
	int leafbrush; /**< \brief Index to first brush. */
	int numBrushes; /**< \brief Number of brushes. */
} PACK;

struct Q3MAPleafface{
	int faceindex; /**< \brief Index in facelist. */
} PACK;

struct Q3MAPleafbrush{
	int brushindex;
} PACK;

struct Q3MAPmodel{
	float mins[3];
	float maxs[3];
	int face;
	int numFaces;
	int brush;
	int numBrush;
} PACK;

struct Q3MAPbrush{
	int brushside;
	int nBrushsides;
	int textureindex;
} PACK;

struct Q3MAPbrushside{
	int planeindex;
	int textureindex;
} PACK;

struct Q3MAPvertex{
	float position[3]; /**< \brief Posistion [x, y, z] */
	float texcoord[2][2]; /**< \brief 0 = surface, 1 = lightmap */
	float normal[3];
	unsigned char color[4]; /**< \brief Color RGBA */
} PACK;

struct Q3MAPmeshvert{
	int offset;
} PACK;

struct Q3MAPeffect{
	char name[64];
	int brush;
	int unknown; // ?
} PACK;

struct Q3MAPface{
	int textureindex;
	int effect;
	int type;
	int vertex;
	int numVertex;
	int meshverts;
	int numMeshverts;
	int lightmap; // index
	int lightmapStart[2];
	int lightmapSize[2];
	float lightmapOrigin[3];
	float lighmapVectors[2][3];
	float normal[3];
	int size[2];
} PACK;

struct Q3MAPlightmap{
	unsigned char map[128][128][3];
} PACK;

struct Q3MAPlightvol{
	unsigned char ambient[3];
	unsigned char directional[3];
	unsigned char dir[2]; // 0 = phi, 1 = theta
} PACK;

struct Q3MAPvisdata{
	int numVectors;
	int sizeVector;// size of each vector in bytes
	unsigned char* visible;
} PACK;

struct Q3MAPLUMP{
	Q3MAPdirentry Entities;
	Q3MAPdirentry Textures;
	Q3MAPdirentry Planes;
	Q3MAPdirentry Nodes;
	Q3MAPdirentry Leafs;
	Q3MAPdirentry Leaffaces;
	Q3MAPdirentry Leafbrushes;
	Q3MAPdirentry Models;
	Q3MAPdirentry Brushes;
	Q3MAPdirentry Brushsides;
	Q3MAPdirentry Vertex;
	Q3MAPdirentry Meshverts;
	Q3MAPdirentry Effects;
	Q3MAPdirentry Faces;
	Q3MAPdirentry Lightmaps;
	Q3MAPdirentry Lightvols;
	Q3MAPdirentry Visdata;
} PACK;

struct Q3MAPHEADER{
	char magic[4]; // id
	int version;
	Q3MAPLUMP lump[17];
} PACK;

#undef PACK

#endif
