/*
 * =====================================================================================
 *
 *       Filename:  bmp.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/21/2009 11:12:53 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include "bmp.h"
#include <string>
#include <stdlib.h>
#include <fstream>
#include <iostream>
#include <memory>
#include <string.h>

ALICE_BEGIN

BMP::BMP(){
    m_cpData = NULL;
    m_cpFilename = NULL;
    m_height = m_width = 0;
}

BMP::BMP(const char* filename){
    m_cpData = NULL;
    m_cpFilename = NULL;
    std::string path = getenv("ALICE_DATADIR");
    path += filename;

    try{
        std::ifstream input(path.c_str());
        if(!input)
            throw "";

        BMPFILEHEADER header;
        BITMAPINFOHEADER infoheader;
        input.read( (char*)&header, sizeof(BMPFILEHEADER) );
        input.read( (char*)&infoheader, sizeof(BITMAPINFOHEADER) );

        input.seekg( header.offsetData, std::ios::beg );
        int size = infoheader.biHeight*infoheader.biWidth*3;//infoheader.biBitCount;
        m_cpData = new char[size];
        input.read( m_cpData, size);

        m_height = infoheader.biHeight;
        m_width = infoheader.biWidth;
        m_cpFilename = new char[strlen(filename)+1];
        memcpy(m_cpFilename, filename, strlen(filename));
        m_cpFilename[strlen(filename)] = '\0';
            std::cout << "IMAGE SIZE: " << std::endl <<
            "W = " << m_width << std::endl <<
            "H = " << m_height << std::endl <<
            "SIZE= " << size << std::endl;

        input.close();
    }catch(const char* msg){
        std::cerr << "file does not exist: " << path << std::endl;
    }
}

BMP::~BMP(){
    if(m_cpData) delete [] m_cpData;
    if(m_cpFilename) delete [] m_cpFilename;
}


const char* BMP::GetData() const{
    return m_cpData;
}

int BMP::GetWidth() const{
    return m_width;
}

int BMP::GetHeight() const{
    return m_height;
}

const char* BMP::GetFilename() const{
    return m_cpFilename;
}


ALICE_END


