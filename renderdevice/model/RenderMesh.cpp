/*
 * RenderMesh.cpp
 *
 *  Created on: Apr 27, 2009
 *      Author: steini
 */

#include <alice/renderdevice/RenderModel.hpp>
#include <memory.h>
#include <stdlib.h>
#include <iostream>

ALICE_BEGIN

RenderMesh::RenderMesh(){
	m_idSkin = 0;
    m_indices = NULL;
	m_nIndices = 0;
}

RenderMesh::RenderMesh(const RenderMesh &rm){
    m_idSkin = rm.m_idSkin;
    m_nIndices = rm.m_nIndices;
    m_indices = new int[m_nIndices];
    if(rm.m_indices){
        memcpy(m_indices, rm.m_indices, sizeof(int)*m_nIndices);
    }else{
        m_indices = NULL;
    }
}

RenderMesh::~RenderMesh(){
	if(m_indices) delete m_indices;
}

void RenderMesh::Set(const int *indice, int numIndice, int skinID){
        m_idSkin = skinID;
        m_nIndices = numIndice;
        m_indices = new int[numIndice];
        memcpy(m_indices, indice, sizeof(int)*numIndice);
}


/*void RenderMesh::AddIndiceVertex(const int *v, int num){
	std::cout << "Add Indice Vertex" << std::endl;
	m_numV = num;
	m_indicesV = new int[num];
	memcpy(m_indicesV, v, sizeof(int)*num);
}
void RenderMesh::AddIndicesTexture(const int *t, int num){
	m_numT = num;
	m_indicesT = new int[num];
	memcpy(m_indicesT, t, sizeof(int)*num);
}
void RenderMesh::AddIndicesNormal(const int *n, int num){
	m_numN = num;
	m_indicesN = new int[num];
	memcpy(m_indicesN, n, sizeof(int)*num);
}*/

void RenderMesh::SetSkinID(int id){
    m_idSkin = id;
}

const int* RenderMesh::GetIndices() const{
    return m_indices;
}

int RenderMesh::GetNumIndices() const{
    //std::cerr << "MESH: " << m_nIndices << std::endl;
	return m_nIndices;
}

int RenderMesh::GetSkinId() const{
    return m_idSkin;
}

std::ostream& operator<< (std::ostream& out, const RenderMesh &m){
    out << "Mesh, " << std::endl;
    out << "SkinId: " << m.m_idSkin << std::endl;
    out << "Number indices: " << m.m_nIndices << std::endl;
    return out;
}

ALICE_END
