/*
 * =====================================================================================
 *
 *       Filename:  Light.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/28/2009 01:56:38 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#include <alice/renderdevice/render/light.h>

ALICE_BEGIN

Light::Light() : m_material(), m_position(){
    m_material.SetKa(1.0, 1.0, 1.0);
    m_material.SetKd(1.0, 1.0, 1.0);

}

Light::~Light(){

}

void Light::SetPosition(const Vector3 &pos){
    m_position = pos;
}

void Light::SetMaterial(const Material &mtl){
    m_material = mtl;
}

const Vector3& Light::GetPosition() const{
    return m_position;
}

const Material& Light::GetMaterial() const{
    return m_material;
}
ALICE_END
