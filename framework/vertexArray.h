/*
 * vertexArray.h
 *
 *  Created on: Apr 25, 2009
 *      Author: steini
 */

#ifndef VERTEXARRAY_H_
#define VERTEXARRAY_H_

#include <stdlib.h>
#include <memory.h>
#include <alice/types.h>

ALICE_BEGIN

typedef struct vtn{
    float x,y,z;
    float nx, ny, nz;
    float s0, t0;
}VTN;

template <typename T>
class VertexArray{
public:
	VertexArray();
	~VertexArray();

	void Push_back(const T *e);
	int Vertices() const;
	//T* At(int loc) const;
	const T* Begin() const;
private:
	T *m_array;
	int m_nVertex;
};



ALICE_END

#endif /* VERTEXARRAY_H_ */
