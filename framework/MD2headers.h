/*
 * =====================================================================================
 *
 *       Filename:  MD2headers.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  02/09/2011 10:57:12 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#ifndef MD2_HEADERS_H
#define MD2_HEADERS_H


#include <framework/types.h>

ALICE_BEGIN

#define PACK	__attribute__((packed))

struct MD2header{
    int magic; // 844121161
    int version;
    int skinWidth;
    int skinHeight;
    int framSize; // size of one frame in bytes.
    int nSkins;     // number of textures
    int nVertices;  // number of vertices
    int nTextureCoord; // number of texture coordinates
    int nTriangles;     // number of triangles
    int nGlCmds;        // number of gl commands
    int nFrames;        // number of frames
    // offsets
    int ofsSkin;        // 64-bytes each
    int ofsTextureCoord;
    int ofsTriangles;
    int ofsFrames;
    int ofsGlCmds;
    int ofsEnd;

} PACK;


struct MD2vertex{
    unsigned char v[3]; // compressed vertex
    unsigned char lightNormalIndex; // index to light normal.
} PACK;

struct MD2texCoord{
    short s;
    short t;
} PACK;

struct MD2frame{
    float scale[3];
    float translate[3];
    char name[16];          //frame name
    MD2vertex vertice[1];
} PACK;

struct MD2triangle{
    short verticeIndex[3];  // the vertices for the triangle, indices in vertexlist.
    short texIndex[3];      // texture indices for triangle, indices in texture coordinate list.
} PACK;

#undef PACK

ALICE_END
#endif
