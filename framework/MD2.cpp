/*
 * MD2.cpp
 *
 *  Created on: Apr 24, 2009
 *      Author: steini
 */

#include <framework/MD2.h>
#include <fstream>
#include <stdlib.h>
#include <memory.h>

ALICE_BEGIN

/** \brief Default constructor, an empty MD2 container, ready to load a file.

**/
MD2::MD2() : ObjectScene(),
    m_nVertices(0),
    m_nFrames(0),
    m_nGlCommands(0),
    m_scale(1.0),
    m_obb(m_position)
{
    m_verticeArray = NULL;
    m_glCommands = NULL;
    m_lightNormals = NULL;
    m_objectID = ALICE_MD2;
    for(int i=0; i<MAX_ANIMATIONS; i++){
        m_radius[i] = 1.0;
    }
}

MD2::MD2(const MD2 &md2) : ObjectScene(md2), m_obb(md2.m_position){
    m_objectID = ALICE_MD2;
    m_nVertices = md2.m_nVertices;
    m_nFrames = md2.m_nFrames;
    m_nGlCommands = md2.m_nGlCommands;
    m_scale = md2.m_scale;
    if(md2.m_verticeArray){
        m_verticeArray = new Vec3[ m_nVertices * m_nFrames ];
        memcpy((char*)m_verticeArray, (char*)md2.m_verticeArray, m_nVertices * m_nFrames * sizeof(Vec3));
    }else{
        m_verticeArray = NULL;
    }
    if( md2.m_glCommands){
        m_glCommands = new int[m_nGlCommands];
        memcpy(m_glCommands, md2.m_glCommands, m_nGlCommands * sizeof(int));
    }else{
        m_glCommands = NULL;
    }
    if( md2.m_lightNormals ){
        m_lightNormals = new int[m_nVertices * m_nFrames];
        memcpy(m_lightNormals, md2.m_lightNormals, m_nVertices * m_nFrames * sizeof(int));
    }else{
        m_lightNormals = NULL;
    }
    for(int i=0; i<MAX_ANIMATIONS; i++){
        m_radius[i] = md2.m_radius[i];
    }
    //char    *m_skins[64];
}

MD2::~MD2(){
    if(m_verticeArray){
        delete [] m_verticeArray;
        m_verticeArray = NULL;
    }
    if(m_glCommands){
        delete [] m_glCommands;
        m_glCommands = NULL;
    }
    if(m_lightNormals){
        delete [] m_lightNormals;
        m_lightNormals = NULL;
    }
}

/** \brief Load a MD2 file.

**/
#ifndef NDEBUG
int MD2::Load(const std::string &f){
    std::string filename = getenv("ALICE_DATADIR");
    filename.append(f);
  //  std::cout << filename << std::endl;
#else
int MD2::Load(const std::string &filename){
#endif
    std::fstream file;
    try{
        file.open( filename.c_str() , std::ios::in | std::ios::binary );
        if(!file)
            throw -1;
        MD2header header;
        file.read( (char*)&header, sizeof(MD2header) );
        if( !(header.magic == 844121161) && !(header.version == 8) ){
            throw -2;
        }
        std::cout << "Valid MD2 file" << std::endl;
        m_nFrames = header.nFrames;
        m_nGlCommands = header.nGlCmds;
        m_nVertices = header.nVertices;
        m_verticeArray = new Vec3[ m_nVertices * m_nFrames];

        m_glCommands = new int[ m_nGlCommands ];
        std::cout << m_nGlCommands << std::endl;
        std::cout << "frames: " << header.nFrames << std::endl;
        std::cout << "vert " << header.nVertices << std::endl;
        m_lightNormals = new int[ m_nVertices * m_nFrames ];
        // buffer to read compresed frame data.
        char *buffer = new char[ m_nFrames * header.framSize];
        // read file
        file.seekg( header.ofsFrames, std::ios::beg);
        file.read( (char*)buffer, m_nFrames * header.nFrames);

        file.seekg( header.ofsGlCmds, std::ios::beg );
        file.read( (char*)m_glCommands, m_nGlCommands*sizeof(int));


        // Decompress frame data.
        MD2frame *frame;
        Vec3 *v;
        int *normals;
        for(int i=0; i<m_nFrames; i++){
            frame = (MD2frame*)&buffer[ header.framSize * i];
            v = &m_verticeArray[ m_nVertices * i];
            normals = &m_lightNormals[ m_nVertices * i];
            for(int j=0; j<m_nVertices; j++){
               // std::cout << ( (int)frame->vertice[j].v[0] * frame->scale[0] ) + frame->translate[0] << std::endl;
                v[j].x = ( (int)frame->vertice[j].v[0] * frame->scale[0] ) + frame->translate[0];
                v[j].y = ( (int)frame->vertice[j].v[1] * frame->scale[1] ) + frame->translate[1];
                v[j].z = ( (int)frame->vertice[j].v[2] * frame->scale[2] ) + frame->translate[2];
                normals[j] = (int)frame->vertice[j].lightNormalIndex;
                //std::cout << v[j].x << std::endl;
            }

        }
        char *skins = new char[header.nSkins*64];
        file.seekg( header.ofsSkin, std::ios::beg);
        file.read( skins, header.nSkins*64);
        std::cout << skins << std::endl;

        delete [] skins;
        //m_skins = new char*[header.nSkins];

        delete [] buffer;
        file.close();
    }catch(int error){
        if(file)
            file.close();
        if(error == -1){
            std::cerr << "File not found: " << filename << std::endl;
        }else if( error == -2){
            std::cerr << "Not a valid MD2 file" << std::endl;
        }

        return error;
    }

    CalcRadius();
	return 1;
}


int MD2::GetNumVertex() const{
    return m_nVertices;
}


int MD2::GetNumGlCommands() const{
    return m_nGlCommands;
}

int MD2::GetNumVertices() const{
    return m_nVertices;
}

const Vec3* MD2::GetVerticeArray() const{
    return m_verticeArray;
}

const int* MD2::GetGlCommands() const{
    return m_glCommands;
}

void MD2::CalcRadius(){
    Vector3 d;
    for(int i=0; i<( m_nFrames * m_nVertices); i++){
        d.Set( m_verticeArray[i].x, m_verticeArray[i].y, m_verticeArray[i].z);
        if( d.GetLength() > m_radius[0] ){
            m_radius[0] = d.GetLength();
        }
    }
    std::cout << m_radius[0] << std::endl;
}

float MD2::GetRadius() const{
    return m_radius[0];
}

bool MD2::Collide(ObjectScene *obj, int *type){
    //std::cout << "col- md2" << std::endl;
    Vector3 p = obj->GetPosition().GetTranslationVector();
    //std::cout << p << std::endl;
    Vector3 d = p - m_position.GetTranslationVector();
    //std::cout << d << std::endl;
    float dist = d.GetLength();
    //std::cout << "dist: " << dist << std::endl;
    //std::cout << "dklfj " << m_radius[0] + obj->GetRadius() << std::endl;
    if( dist < ( m_radius[0] + obj->GetRadius() )){
        *type = obj->GetObjectId();
        //std::cout << "Collision" << std::endl;
        return true;
    }
    return false;
}

void MD2::DoCollide(int type){
    if( type == 100 ){
        std::cout << "BULLET COLLISION" << std::endl;

    }
}

ALICE_END
