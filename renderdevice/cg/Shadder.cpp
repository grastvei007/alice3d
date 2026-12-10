/*
 * =====================================================================================
 *
 *       Filename:  Shadder.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/28/2009 11:34:49 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include "Shadder.h"
#include <iostream>

ALICE_BEGIN

Shadder::Shadder(){
    m_ok = true;
    //extern CGcontext m_CgContext;
/*    m_CgContext = cgCreateContext();
    if (m_CgContext == 0)	{
        std::cerr << "Failed To Create Cg Context" << std::endl;
        m_ok = false;
		exit(-1);													// We Cannot Continue
	}


    CGprofile test = cgGLGetLatestProfile(CG_GL_VERTEX);
	//m_CgVertexProfile = cgGLGetLatestProfile(CG_GL_VERTEX);
    if (test == CG_PROFILE_UNKNOWN){
        std::cerr << "Invalid vertex profile" << std::endl;
        CGerror Error = cgGetError();
        std::cerr << cgGetErrorString(Error) << std::endl;
        m_ok = false;
    //    exit(-1);													// We Cannot Continue
    }
    cgGLSetOptimalOptions(test);


    m_CgFragmentProfile = cgGLGetLatestProfile(CG_GL_FRAGMENT);

    if( m_CgFragmentProfile == CG_PROFILE_UNKNOWN){
        std::cerr << "Unsupported Graphics Card! Could Not Find A Suitable Fragment Shader Profile!" << std::endl;
        CGerror Error = cgGetError();
        m_ok = false;
        std::cerr << cgGetErrorString(Error) << std::endl;
      //  exit(-1);

    }
    cgGLSetOptimalOptions(m_CgFragmentProfile);
    */
}
Shadder::~Shadder(){
    //TODO: Destroy programs.

  //  cgDestroyContext(m_CgContext);
}


void Shadder::LoadFile(const char* filename){

}

/** \brief Determine if initialization is sucess.

**/
bool Shadder::isReady() const{
    return m_ok;
}

ALICE_END
