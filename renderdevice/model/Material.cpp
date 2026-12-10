/*
 * Material.cpp
 *
 *  Created on: Apr 6, 2009
 *      Author: steini
 */

#include <alice/renderdevice/Skin.hpp>

ALICE_BEGIN

Material::Material(){
	for(int i=0; i<3; ++i){
			m_Ka[i] = 0.5;
			m_Kd[i] = 0.5;
			m_Ks[i] = 0.5;
		}
		m_Ns = 0.95;
		m_d = 1.0;
		m_illum = 2;
}

Material::Material(const ObjMaterial &mtl){
    m_Ns = mtl.GetNs();
    m_d = mtl.GetD();
    m_illum = mtl.GetIllum();
    Vec3 ka = mtl.GetKa();
    m_Ka[0] = ka.x; m_Ka[1] = ka.y; m_Ka[2] = ka.z;
    Vec3 kd = mtl.GetKd();
    m_Kd[0] = kd.x; m_Kd[1] = kd.y; m_Kd[2] = kd.z;
    Vec3 ks = mtl.GetKs();
    m_Ks[0] = ks.x; m_Ks[1] = ks.y; m_Ks[2] = ks.z;
}

Material::~Material(){

}

Material::Material(const Material &mtl){
	for(int i=0; i<3; ++i){
		m_Ka[i] = mtl.m_Ka[i];
		m_Kd[i] = mtl.m_Kd[i];
		m_Ks[i] = mtl.m_Ks[i];
	}
	m_Ns = mtl.m_Ns;
	m_d = mtl.m_d;
	m_illum = mtl.m_illum;
}

void Material::SetKa(float r, float g, float b){
	m_Ka[0] = r;
	m_Ka[1] = g;
	m_Ka[2] = b;
}
void Material::SetKd(float r, float g, float b){
	m_Kd[0] = r;
	m_Kd[1] = g;
	m_Kd[2] = b;
}
void Material::SetKs(float r, float g, float b){
	m_Ks[0] = r;
	m_Ks[1] = g;
	m_Ks[2] = b;
}
void Material::SetNi(float ni){
	m_Ns = ni;
}
void Material::SetD(float d){
	m_d = d;
}
void Material::SetIllum(int illum){
	m_illum = illum;
}
void Material::SetNs(float ns){
	m_Ns = ns;
}

const float* Material::GetKa() const{
	return m_Ka;
}
const float* Material::GetKd() const{
	return m_Kd;
}
const float* Material::GetKs() const{
	return m_Ks;
}
float Material::GetNs() const{
	return m_Ns;
}
float Material::GetD() const{
	return m_d;
}
int	Material::GetIllum() const{
	return m_illum;
}


//operators.
Material& Material::operator=(const Material &mtl){
	if(this != &mtl){
		for(int i=0; i<3; ++i){
			m_Ka[i] = mtl.m_Ka[i];
			m_Kd[i] = mtl.m_Kd[i];
			m_Ks[i] = mtl.m_Ks[i];
		}
		m_Ns = mtl.m_Ns;
		m_d = mtl.m_d;
		m_illum = mtl.m_illum;
	}
	return *this;
}


Material& Material::operator=(const ObjMaterial &mtl){
//    if( this != &mtl){
        m_Ns = mtl.GetNs();
        m_d = mtl.GetD();
        m_illum = mtl.GetIllum();
        Vec3 ka = mtl.GetKa();
        m_Ka[0] = ka.x; m_Ka[1] = ka.y; m_Ka[2] = ka.z;
        Vec3 kd = mtl.GetKd();
        m_Kd[0] = kd.x; m_Kd[1] = kd.y; m_Kd[2] = kd.z;
        Vec3 ks = mtl.GetKs();
        m_Ks[0] = ks.x; m_Ks[1] = ks.y; m_Ks[2] = ks.z;

  //  }
    return *this;
}


bool Material::operator==(const Material &mtl){
	if( ((m_Ka[0] == mtl.m_Ka[0]) && (m_Ka[1] == mtl.m_Ka[1]) && (m_Ka[2] == mtl.m_Ka[2]) ) &&
			( (m_Kd[0] == mtl.m_Kd[0]) && (m_Kd[1] == mtl.m_Kd[1]) && (m_Kd[2] == mtl.m_Kd[2]) ) &&
			( (m_Ks[0] == mtl.m_Ks[0]) && (m_Ks[1] == mtl.m_Ks[1]) && (m_Ks[2] == mtl.m_Ks[2]) ) &&
			(m_Ns == mtl.m_Ns ) &&
			(m_d == mtl.m_d ) &&
			( m_illum == mtl.m_illum)

		){
			return true;
		}

	return false;
}
/**
newmtl Material
Ns 96.078431
Ka 0.000000 0.000000 0.000000
Kd 0.255138 0.136242 0.540849
Ks 0.380392 0.380392 0.380392
Ni 1.000000
d 1.000000
illum 2
**/
std::ostream& operator << (std::ostream &out, const Material &material){
    out << "Ns " << material.m_Ns << std::endl;
    out << "Ka " << material.m_Ka[0] << " " << material.m_Ka[1] << " " << material.m_Ka[2] << std::endl;
    out << "Kd " << material.m_Kd[0] << " " << material.m_Kd[1] << " " << material.m_Kd[2] << std::endl;
    out << "Ks " << material.m_Ks[0] << " " << material.m_Ks[1] << " " << material.m_Ks[2] << std::endl;
    out << "Ni " << material.Ni << std::endl;
    out << "d " << material.m_d << std::endl;
    out << "illum " << material.m_illum << std::endl;

    /*	float m_Ns;// 96.078431
	float m_Ka[3];// 0.000000 0.000000 0.000000
	float m_Kd[3];// 0.640000 0.640000 0.640000
	float m_Ks[3];// 0.500000 0.500000 0.500000
	float Ni;// 1.000000
	float m_d;// 1.000000
	int m_illum;// 2
*/
    return out;
}
ALICE_END
