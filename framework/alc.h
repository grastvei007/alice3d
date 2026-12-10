/*
 * =====================================================================================
 *
 *       Filename:  alc.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  07/19/2009 02:20:27 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#ifndef ALC_H
#define ALC_H

#include <alice/types.h>

ALICE_BEGIN

/** \file alc.h
This file contains structs to read and write .alc files.

**/


/**
    From every .alc file no matter what it starts with this
    information. This is the basic needed to determine the file and read
    it.
**/
typedef struct alc_id{
    int headersize; // file header size to read
    float flag; // determine filetype. What to read next.
}ALC_ID;

/**
    Header for .alc images.

**/
typedef struct alc_image{
    int width;
    int height;
    int bpp;
    int layer;
}ALC_IMAGE;


/*
typedef struct alc_version{
    float version;
}ALC_VERSION;
*/
typedef struct alc_file_header{
    char objectName[24];
    int numVertex;
    int vertexType;
    int offsetVertexArray;
    int numSkins;
    int offsetSkins;
    int numMeshes;
    int offsetMeshes;
    int numImages;
    int offsetImages;
    int numMaterial;
    int offsetMaterial;

}ALC_HEADER;

ALICE_END

#endif
