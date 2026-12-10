/*
 * Material.cpp
 *
 *  Created on: Oct 20, 2009
 *      Author: steini
 */

#include <framework/obj.h>
#include <iostream>

ALICE_BEGIN

ObjMaterial::ObjMaterial() :
    m_name(),
    m_texturename()
{

}

ObjMaterial::ObjMaterial(const ObjMaterial &material) :
    m_name(material.m_name),
    m_texturename(material.m_texturename)
{
    m_Ns = material.m_Ns;
        m_Ka = material.m_Ka;
        m_Kd = material.m_Kd;
        m_Ks = material.m_Ks;

    m_Ni = material.m_Ni;
    m_d = material.m_d;
    m_illum = material.m_illum;
}

ObjMaterial::~ObjMaterial(){

}

void ObjMaterial::SetName(const std::string &str){
    m_name = str;
}

const std::string& ObjMaterial::GetName() const{
    return m_name;
}

float ObjMaterial::GetNs() const{
    return m_Ns;
}

Vec3 ObjMaterial::GetKa() const{
    return m_Ka;
}

Vec3 ObjMaterial::GetKd() const{
    return m_Kd;
}

Vec3 ObjMaterial::GetKs() const{
    return m_Ks;
}

float ObjMaterial::GetNi() const{
    return m_Ni;
}

float ObjMaterial::GetD() const{
    return m_d;
}

int ObjMaterial::GetIllum() const{
    return m_illum;
}

const std::string& ObjMaterial::GetTextureName() const{
    return m_texturename;
}

bool ObjMaterial::hasTexture() const{
    return !m_texturename.empty();
}

std::ostream &operator<< (std::ostream &out, const ObjMaterial &mtl){
    out << "newmtl " << mtl.m_name << std::endl
    << "Ns " << mtl.m_Ns << std::endl
    << "Ka " << mtl.m_Ka.x << " " << mtl.m_Ka.y << " " << mtl.m_Ka.z << std::endl
    << "Kd " << mtl.m_Kd.x << " " << mtl.m_Kd.y << " " << mtl.m_Kd.z << std::endl
    << "Ks " << mtl.m_Ks.x << " " << mtl.m_Ks.y << " " << mtl.m_Ks.z << std::endl
    << "Ni " << mtl.m_Ni << std::endl
    << "d " << mtl.m_d << std::endl
    << "illum " << mtl.m_illum << std::endl;

    return out;
}
ALICE_END
