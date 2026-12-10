/*
 * =====================================================================================
 *
 *       Filename:  Device_render3D.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  01/15/2011 11:28:39 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include <alice/renderdevice/Device.h>
#include <alice/renderdevice/render/renderCube.h>
#include <alice/renderdevice/render/renderMD2.h>
#if DEBUG
    #include <iostream>
#endif

ALICE_BEGIN

void Device::DrawCube(ObjectDrawable *cube){
    RenderCube *rc = (RenderCube*)cube;
    BindSkin( rc->GetSkinId() );
    rc->Draw();


}

void Device::DrawMD2(ObjectDrawable *md2){
    RenderMD2 *model = dynamic_cast<RenderMD2*>(md2);


    model->Interpolate();
    BindSkin( model->GetSkinId() );
    model->Draw(1.0);


}

ALICE_END
