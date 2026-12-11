/*
 * =====================================================================================
 *
 *       Filename:  ModelManager_files.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  08/07/2009 08:49:39 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include <renderdevice/RenderDevice.hpp>
#include <string.h>
#include <string>
#include <fstream>
#include <sstream>

#include <vector>
#include <math/include/vector.h>
#include <renderdevice/render/vertex.h>
#include <renderdevice/RenderModel.hpp>
ALICE_BEGIN


typedef struct iList{
    int start;
    int end;
}AS;


/** \brief Put a file into a rendermodel if the file format is supported.

    \return int id to rendermodel.


**/
int ModelManager::AddModel(const char *filename){
    int id = -1;

    if( strcmp(&filename[strlen(filename)-3], "obj") == 0){
        id = LoadObj(filename );
    }else{
        std::cout << "Unsupported fileformat: " << filename << std::endl;
    }

    return id;
}


int ModelManager::LoadObj(const char *filename ){
#if DEBUG
    std::cerr << "LoadObj()" << std::endl;
#endif
    Obj obj(filename);
#if DEBUG
    std::cerr << "Created obj object" << std::endl << "Building render model" << std::endl;
#endif
    RenderModel rm( obj );
#if DEBUG
    std::cerr << "Render model ready!" << std::endl;
#endif


    return AddModel(rm);
}

ALICE_END
