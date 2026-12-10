/*
 * =====================================================================================
 *
 *       Filename:  Quaternion.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/06/2009 02:48:55 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include "include/quaternion.h"
#include "include/matrix4.h"

namespace alice{

Quaternion::Quaternion(){
//	MakeFromEuler(0, 0, 0);
	m_x = 0.0;
	m_y = 0.0;
	m_z = 0.0;
	m_w = 1.0;
}

/*Quaternion::Quaternion(const Quaternion &q){
	this->x = q.x;
	this->y = q.y;
	this->z = q.z;
	this->w = q.w;
}*/

Quaternion::~Quaternion(){

}

/** \brief Builds a Quaternion from euler angles.
 *
 * roll - rotation around x-axis.
 * pitch - rotation around y-axis.
 * yaw - rotation around z-axis.
 *
 * The Quaternion is constructed as follows
 * Q = Qyaw Qpitch Qroll.
 *
 * \param froll rotation around x-axis.
 * \param fpitch rotation around y-axis.
 * \param fyaw rotation around z-axis.
 *
 * */
void Quaternion::MakeFromEuler(float f_pitch, float f_yaw, float f_roll){
	f_pitch *= 0.5;
	f_yaw *= 0.5;
	f_roll *= 0.5;

	// calculating sin and cos combinations
	float cX = cosf(f_pitch);
	float cY = cosf(f_yaw);
	float cZ = cosf(f_roll);

	float sX = sinf(f_pitch);
	float sY = sinf(f_yaw);
	float sZ = sinf(f_roll);

	float cYcZ = cY * cZ;
	float sYsZ = sY * sZ;

	float cYsZ = cY * sZ;
	float sYcZ = sY * cZ;

	this->m_w = cX * cYcZ + sX * sYsZ;
	this->m_x = sX * cYcZ - cX * sYsZ;
	this->m_y = cX * sYcZ + sX * cYsZ; //sYcZ + sX * cYsZ;
	this->m_z = cX * cYsZ - sX * sYcZ;
	//quat->y = cr * sp * cy + sr * cp * sy;
	//	quat->z = cr * cp * sy - sr * sp * cy;
}


/** \brief Constructs a rotation matrix from this Quaternion.
 *
 * Takes this Quaternion and creates a rotation values, the matrix where those
 * values will be stored has to be a 4x4 matrix.
 *
 *
 * \param Matrix *m pointer to a matrix that will describe this Quaternion.
 *
 * */
void Quaternion::GetRotationMatrix(Matrix4 *pMatrix) const{
	if(pMatrix){
		pMatrix->Identity();

		float x2 = m_x + m_x;
		float y2 = m_y + m_y;
		float z2 = m_z + m_z;

		float xx = m_x * x2;
		float xy = m_x * y2;
		float xz = m_x * z2;

		float yy = m_y * y2;
		float yz = m_y * z2;
		float zz = m_z * z2;

		float wx = m_w * x2;
		float wy = m_w * y2;
		float wz = m_w * z2;

		float t[16];

		t[0] = 1.0 - (yy + zz);
		t[1] = xy - wz;
		t[2] = xz + wy;
		t[3] = 0.0;

		t[4] = xy + wz;
		t[5] = 1.0 - (xx + zz);
		t[6] = yz - wx;
		t[7] = 0.0;

		t[8] = xz - wy;
		t[9] = yz + wx;
		t[10]= 1.0 - (xx + yy);
		t[11] = 0.0;

		t[12] = 0.0;
		t[13] = 0.0;
		t[14] = 0.0;
		t[15] = 1.0;

		pMatrix->Set(t);

	}
}

/*void Quaternion::GetRotationMatrix3f(Matrix3f *pMatrix3f) const{
	if(pMatrix3f){
	//	pMatrix->Identity();

		float x2 = x + x;
		float y2 = y + y;
		float z2 = z + z;

		float xx = x * x2;
		float xy = x * y2;
		float xz = x * z2;

		float yy = y * y2;
		float yz = y * z2;
		float zz = z * z2;

		float wx = w * x2;
		float wy = w * y2;
		float wz = w * z2;

		float t[9];

		t[0] = 1.0 - (yy + zz);
		t[1] = xy - wz;
		t[2] = xz + wy;
	//	t[3] = 0.0;

		t[3] = xy + wz;
		t[4] = 1.0 - (xx + zz);
		t[5] = yz - wx;
		//t[7] = 0.0;

		t[6] = wz - wy;
		t[7] = yz + wx;
		t[8]= 1.0 - (xx + yy);

//		pMatrix3f->Set(t);

	}

}*/

Quaternion Quaternion::Inverse( void ) const{
	Quaternion res = *this;
	res.InverseSelf();
	return res;
}

void Quaternion::InverseSelf( void ){
	this->m_x *= -1;
	this->m_y *= -1;
	this->m_z *= -1;
}

void Quaternion::Normalize(){
	float length;
	length = this->Length();
	if(length){
		float inverseLength = 1.0 / length;
		m_x *= inverseLength;
		m_y *= inverseLength;
		m_z *= inverseLength;
		m_w *= inverseLength;
	}
}

float Quaternion::Length() const{
	float length;
	length = m_x * m_x + m_y * m_y + m_z * m_z + m_w * m_w;
	return sqrt(length);
}


void Quaternion::operator *=(const Quaternion &q){
	float _w = m_w*q.m_w - m_x*q.m_x - m_y*q.m_y - m_z*q.m_z;
	float _x = m_w*q.m_x + m_x*q.m_w + m_y*q.m_z - m_z*q.m_y;
	float _y = m_w*q.m_y + m_y*q.m_w + m_z*q.m_x - m_x*q.m_z;
	float _z = m_w*q.m_z + m_z*q.m_w + m_x*q.m_y - m_y*q.m_x;
	m_x = _x;
	m_y = _y;
	m_z = _z;
	m_w = _w;

}

Quaternion& Quaternion::operator =(const Quaternion &q){
	if(this != &q){
		this->m_x = q.m_x;
		this->m_y = q.m_y;
		this->m_z = q.m_z;
		this->m_w = q.m_w;
	}
	return *this;
}

}; // end namespace alice
