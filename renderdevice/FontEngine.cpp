/*
 * =====================================================================================
 *
 *       Filename:  FontEngine.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/12/2010 12:49:57 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#include <renderdevice/RenderDevice.hpp>
#include <renderdevice/render/glString.h>

ALICE_BEGIN

FontEngine::FontEngine(){

}

FontEngine::~FontEngine(){

}

void FontEngine::InsertString(const char *str, Vec2 pos, float lifetime, int viewport){
    glString glstr(str, lifetime);
    glstr.SetPosition(pos.x, pos.y);
}

ALICE_END
