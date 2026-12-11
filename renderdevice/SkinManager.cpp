/*
 * SkinManager.cpp
 *
 *  Created on: Apr 6, 2009
 *      Author: steini
 */

#include <renderdevice/RenderDevice.hpp>
#include <renderdevice/Skin.hpp>
#include <renderdevice/image/bmp.h>
#include <renderdevice/image/jpg.h>
#include <GL/glu.h>
#include <map>
#include <fstream>

#if DEBUG
    #include <stdio.h>
#endif

ALICE_BEGIN

SkinManager::SkinManager(){
	Material mtl;
	m_materials.push_back(mtl);
	Skin skin;
	skin.SetMaterialID(0);
	m_skins.push_back(skin);

#if DEBUG // Clear the log file.
    FILE *fp;
    fp = fopen("db.log","w");
    fclose(fp);
#endif
}

SkinManager::~SkinManager(){
    std::map<std::string,unsigned int>::iterator iter;// = m_texture.begin();
    for(iter = m_texture.begin(); iter != m_texture.end(); iter++){

    }
}


int SkinManager::AddSkin(const Skin &skin){
    Skin tempskin(skin);
    const Material *mtl = skin.GetMaterial();
    if(mtl){
        tempskin.SetMaterialID(
                AddMaterial( *mtl) );
    }else{
        tempskin.SetMaterialID(0  );
    }

    if( tempskin.m_temp_filenames[ALICE_TEXTURE2D]){
        std::string file;
/*#if DEBUG
    file = getenv("ALICE_DATADIR");
#else
    std::cout << "SKIN MANAGER - not RELEASE path set. ::AddSkin" << std::endl;
#endif*/
    file.append( *tempskin.m_temp_filenames[ALICE_TEXTURE2D] );
    tempskin.m_textureID[ALICE_TEXTURE2D] = LoadTexture(file.c_str() );
    }

	m_skins.push_back(tempskin);
	return (m_skins.size()-1);
}

const Skin& SkinManager::GetSkin(int id) const{
	return m_skins.at(id);
}

int SkinManager::AddMaterial(const Material& mtl){
    m_materials.push_back(mtl);
    return (m_materials.size()-1);
}

const Material& SkinManager::GetMaterial(int id) const{
    return m_materials.at(id);
}

/** \brief Loads a texture.

    \param the filename to load.
    \return id to loaded texture.
*/
#ifndef NDEBUG
int SkinManager::LoadTexture(const char *file){
    std::string f = getenv("ALICE_DATADIR");
    f.append(file);
    const char *filename = f.c_str();
   // std::cout << filename << std::endl;
    std::string dbid = file;
#else
int SkinManager::LoadTexture(const char *filename){
    std::string dbid = filename;
#endif
    // test if texture is already loaded, if that is true it is
    // not necessary to load it again.
    std::map<std::string,unsigned int>::iterator iter = m_texture.find(filename);
    if( iter != m_texture.end() ){
        return iter->second;
    }
    ;

#if DEBUG
    FILE *fp;
    fp = fopen("db.log", "a");
    fputs("TL ", fp);
    fputs(dbid.c_str(), fp);
    fputs(" ", fp);
    fclose(fp);
#endif

    int id = -1;
    if( strcmp( (filename+(strlen(filename)-3)), "bmp") == 0 ) {
        // TODO: test if texture already loaded.
        BMP bmp(filename);
        int id = LoadImage( (void*)&bmp);
       // std::cerr << "ID: " << id << std::endl;
        if(id >= 0){
            m_texture.insert( std::make_pair(dbid, id) );
#if DEBUB
    FILE *fp;
    fp = fopen("db.log", "a");
    fputs(id, fp);
    fputs("\n", fp);
    fclose(fp);
    //std::cout << "Texture: " << filename << std::endl;
#endif
            return id;
        }
        else{
            std::cerr << "Error loading texture: " << filename <<  std::endl;
        }
    }else if( strcmp( (filename+(strlen(filename)-3)), "jpg") == 0  ){
        JPG jpg(filename);
        int id = LoadImage( (void*)&jpg);
       // std::cout << "Jpeg-texture-id: " << id << std::endl;
        if(id >= 0){
            m_texture.insert( std::make_pair(dbid, id) );
#if DEBUB
    FILE *fp;
    fp = fopen("db.log", "a");
    fputs(id, fp);
    fputs("\n", fp);
    fclose(fp);
#endif
            return id;
        }

    }else{
        try{ // try to load a texture without file-extension, for supported file formats.
            std::ifstream f;
            std::string name = filename;
            name.append(".jpg");
           // std::cout << name << std::endl;
            f.open(name.c_str() );
            if(f){
                f.close();
                JPG jpg(name.c_str());
                int id = LoadImage( (void*)&jpg);
             //   std::cout << "Jpeg-texture-id: " << id << std::endl;
                if(id >= 0){
                    m_texture.insert( std::make_pair(dbid, id) );
#if DEBUB
    FILE *fp;
    fp = fopen("db.log", "a");
    fputs(id, fp);
    fputs("\n", fp);
    fclose(fp);
#endif
                    return id;
                }
            }else{
                f.close();
            }

            throw "";
        }catch(...){
#if DEBUB
    FILE *fp;
    fp = fopen("db.log", "a");
    fputs(id, fp);
    fputs("\n", fp);
    fclose(fp);
#endif
            std::cout << "Texture supported:" << std::endl;
            std::cout << "    jpg" << std::endl
                      << "    bmp" << std::endl;
            std::cout << "Error - Unsupported file type!! " << filename << std::endl;
        }
    }


    return id;
}
#include "SDL/SDL.h"

/** \brief A image is loaded into openGL.

**/
int SkinManager::LoadImage(void *image){
 unsigned int id;// = -1;
    Image *img = (Image*)image;
    if(img->GetData() ){
     //   std::cout << *img << std::endl;
        glGenTextures( 1, &id );
	    glBindTexture( GL_TEXTURE_2D, id );

	    glTexImage2D( GL_TEXTURE_2D, 0, 3, img->GetWidth(), img->GetHeight(), 0, GL_BGR, GL_UNSIGNED_BYTE, img->GetData() );
	    glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR );
	    glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR );



    }else{
        return -1;
    }

    return id;

}

/** \brief Get the texture id for a loaded file.

    This is a lookup to the loaded textures. If the file is
    in the database the texture id is returned. If the file is not
    in the database -1 is returned, as error.

**/
int SkinManager::GetTextureID(const std::string &filename){
#if DEBUG
    //std::cout << "Texture id: filename - " << filename << " id- ";
#endif
    std::map<std::string,unsigned int>::iterator iter = m_texture.find(filename);
    if( iter != m_texture.end() ){
#if DEBUG
   // std::cout << iter->second << std::endl;
#endif
       return  iter->second;
    }
#if DEBUG
    //std::cout << "-1" << std::endl;
#endif
    return -1;
}


/** \brief Print information about a skin.

    \param int id to skin

**/
void SkinManager::PrintSkinInfo(int id){
    std::cout << m_skins.at(id) << std::endl;
}


ALICE_END
