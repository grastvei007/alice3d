/*
 * =====================================================================================
 *
 *       Filename:  billboard.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/12/2010 08:50:44 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include <alice/renderdevice/model/billboard.h>
#include <alice/renderdevice/RenderDevice.hpp>
#include <iostream>


ALICE_BEGIN

Billboard::Billboard(){

}

Billboard::~Billboard(){

}

void Billboard::CalculateOrientation(const Vector3 *vp){
    RenderDevice *device = device->Instance();
    if(device->GetPerspective() == ALICE_TWOD){

    }else{
            std::cout << "Implement billboard for perspective projection." << std::endl;
    }


}

ALICE_END
