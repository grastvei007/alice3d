/*
 * Vertex.h
 *
 *  Created on: Apr 6, 2009
 *      Author: steini
 */

#ifndef VERTEX_H_
#define VERTEX_H_

enum vertex_type{
    RENDER_VERTEX,
	RENDER_VERTEX_TEXTURE,
	RENDER_VERTEX_NORMAL,
	RENDER_VERTEX_TEXTURE_NORMAL
};


typedef struct vertex_vtn{
	float x,y,z;
	float t0, s0;
	float nx,ny,nz;
}VERTEX_VTN;

const int size_VERTEX_VTN = 8;
const int size_VERTEX_VTN_byte = 32;

typedef struct vertex_vt{
	float x,y,z;
	float t0, s0;
}VERTEX_VT;


#endif /* VERTEX_H_ */
