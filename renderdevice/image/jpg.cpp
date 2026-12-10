/*
 * =====================================================================================
 *
 *       Filename:  jpg.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/26/2009 07:00:50 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include "jpg.h"
#include "jpeg.h"
#include <iostream>
#include <memory.h>

ALICE_BEGIN

JPG::JPG(){

}

JPG::JPG(const char *filename){
    //std::cerr << "JPEG object" << std::endl;
    imageRGB img = read_JPEG_file((char*)filename);

    m_cpData = new char[img.width*img.height*3];
    for(int i=0; i<(img.width*img.height*3); i++){
        m_cpData[i] = img.data[i];
    }
    //memcpy(m_cpData, img.data, sizeof(char)*img.width*img.height*3);
    m_cpFilename = NULL;
        m_width = img.width;
    m_height = img.height;

           m_cpFilename = new char[strlen(filename)+1];
        memcpy(m_cpFilename, filename, strlen(filename));
        m_cpFilename[strlen(filename)] = '\0';
    delete img.data;
}

JPG::~JPG(){
    if(m_cpData) delete m_cpData;
    if(m_cpFilename) delete m_cpFilename;
}

const char* JPG::GetData() const{
    return m_cpData;
}

int JPG::GetWidth() const{
    return m_width;
}

int JPG::GetHeight() const{
    return m_height;
}

const char* JPG::GetFilename() const{
    return m_cpFilename;
}

ALICE_END

