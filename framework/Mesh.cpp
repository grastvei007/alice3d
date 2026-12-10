/*
 * Mesh.cpp
 *
 *  Created on: Oct 20, 2009
 *      Author: steini
 */

#include <framework/obj.h>
#include <iostream>


ALICE_BEGIN

Mesh::Mesh(const std::vector<ObjMaterial> &m, const std::string &name) :
    m_material(m),
    m_name(name),
    m_materialID(-1)
{

}

Mesh::Mesh(const Mesh &m) :
    m_material(m.m_material),
    m_name(m.m_name),
    m_indexlist(m.m_indexlist),
    m_materialID(m.m_materialID)
{

}

Mesh::~Mesh(){

}

/** \brief Set the material name.

**/
void Mesh::SetMaterialName(const std::string &s){
    m_materialname = s;
    //m_materialID = GetMaterialID();
}

/** \brief Add an index to the index list.

**/
void Mesh::AddIndex(size_t index){
    m_indexlist.push_back((int)index);
}


/** \brief Return a list of indices for the this mesh.

    The list of indices describe the vertices used to draw this mesh.
**/
const std::vector<int>& Mesh::GetIndexList() const{
    return m_indexlist;
}

int Mesh::GetNumberIndices() const{
    return m_indexlist.size();
}

/** \brief Return the material id in the material list for this object.

    \return (int) the material ID, -2 if not available.

**/
int Mesh::GetMaterialID(){
    if(m_materialID == -1){
        m_materialID = -2; // not found.
        for(unsigned int i=0; i<m_material.size(); i++){
            if( (m_material[i].GetName() == m_materialname) ){
                m_materialID = i;
                break;
            }
        }
    }

    return m_materialID;
}

const ObjMaterial& Mesh::GetMaterial() const{
    if( m_materialID < 0)
        std::cerr << "Material Id is invalid, id(" << m_materialID << ")" << std::endl;
    return m_material.at( m_materialID);
}

bool Mesh::hasMaterial() const{
    if( m_materialID >= 0 )
        return true;

    return false;
}


ALICE_END
