/*
 * =====================================================================================
 *
 *       Filename:  Device_render2D.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  08/28/2010 04:06:14 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#include <alice/renderdevice/Device.h>
#include <iostream>

ALICE_BEGIN

void Device::DrawRectangle2D(Rectangle2D *r){
    //std::cout << "ds";
    BindSkin( m_skinmanager->GetSkin(r->GetSkinID() ));
    r->Draw();
}


ALICE_END

