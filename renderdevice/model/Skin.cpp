/*
 * Skin.cpp
 *
 *  Created on: Apr 6, 2009
 *      Author: steini
 */

#include <alice/renderdevice/Skin.hpp>
#include <iostream>

ALICE_BEGIN

Skin::Skin(){
	m_materialID = -1;
	for(int i=0; i<NumTextures; i++){
		m_textureID[i] = -1;
	}
	m_temp_material = new Material();
	m_temp_filenames = new std::string *[NumTextures];
	for(int i=0; i<NumTextures; i++){
        m_temp_filenames[i] = NULL;
	}
}

Skin::Skin(const Skin &skin){
    m_materialID = skin.m_materialID;
    for(int i=0; i<NumTextures; i++){
        m_textureID[i] = skin.m_textureID[i];
    }
    if(skin.m_temp_material){
        m_temp_material = new Material( *skin.m_temp_material);
    }else{
        m_temp_material = NULL;
    }
    m_temp_filenames = new std::string *[NumTextures];
	for(int i=0; i<NumTextures; i++){
	    if(skin.m_temp_filenames[i]){
            m_temp_filenames[i] = new std::string( *skin.m_temp_filenames[i] );
	    }else{
            m_temp_filenames[i] = NULL;
	    }
	}

}


Skin::~Skin(){
    if( m_temp_material ) delete m_temp_material;
    if( m_temp_filenames ){
        for( int i=0; i<NumTextures; i++){
            if( m_temp_filenames[i] ){
                delete m_temp_filenames[i];
            }
        }
        delete [] m_temp_filenames;
    }
}

void Skin::AddMaterial(const Material &mtl){
    if( m_temp_material ) delete m_temp_material;
    m_temp_material = new Material( mtl );
}

void Skin::AddTexture( texture_types tp, const char *filename){
    if(m_temp_filenames[tp] ) delete m_temp_filenames[tp];
    m_temp_filenames[tp] = new std::string( filename );
}

void Skin::SetMaterialID(int id){
	m_materialID = id;
}
void Skin::SetTextureID(texture_types tp, int id){
	m_textureID[tp] = id;
	std::cout << "Skin texture id: " << id << std::endl;
}

int Skin::GetMaterialID() const{
	return m_materialID;
}
int Skin::GetTextureID(texture_types tp) const{
	return m_textureID[tp];
}

const Material* Skin::GetMaterial() const{
    return m_temp_material;
}

bool Skin::Has(texture_types tp) const {
    if(m_textureID[tp] >= 0){
        return true;
    }
    return false;
}

Skin& Skin::operator=(const Skin &skin){
    if(this != &skin){
        m_materialID = skin.GetMaterialID();
        m_temp_filenames = new std::string *[NumTextures];
        for(int i=0; i<NumTextures; i++){
            m_textureID[i] = skin.m_textureID[i];
            if( skin.m_temp_filenames[i] ){
                m_temp_filenames[i] = new std::string( *skin.m_temp_filenames[i] );
            }else{
                m_temp_filenames[i] = NULL;
            }
        }
        if( skin.m_temp_material) m_temp_material = new Material( *skin.m_temp_material );
    }
    return *this;
}

std::ostream& operator << (std::ostream &out, const Skin &skin){
    out << "SKIN" << std::endl
    << " -MaterialID( " << skin.m_materialID << " )" << std::endl;

    return out;
}

ALICE_END
