/*
 * =====================================================================================
 *
 *       Filename:  filename.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  09/06/2009 09:49:27 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#include <framework/filename.h>
#include <iostream>
#include <stdlib.h>

ALICE_BEGIN

Filename::Filename(){
    m_filename = getenv("ALICE_DATADIR");
}

Filename::Filename(const char *filename){
    m_filename = getenv("ALICE_DATADIR");
    m_filename += filename;
}

Filename::Filename(const Filename & filename){
    m_filename = filename.m_filename;
}

Filename::~Filename(){

}

const std::string& Filename::GetFilename() const{
    return m_filename;
}


Filename& Filename::operator=(const Filename &filename){
    if(this != &filename){
        m_filename = filename.m_filename;
    }
    return *this;
}

void Filename::operator=(const char *filename){
    m_filename += filename;
}

ALICE_END

