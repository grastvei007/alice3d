/*
 * =====================================================================================
 *
 *       Filename:  Matrix4.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/06/2009 02:48:13 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include "include/matrix4.h"
#include "include/vector.h"
#include "include/quaternion.h"
#include "include/math.h"

#include <iostream>

namespace alice{

/** \brief Initialize a Matrix, and it is set to be
    an identity matrix.

**/
Matrix4::Matrix4(){
    this->Identity();
}

Matrix4::~Matrix4(){

}

Matrix4::Matrix4(const Matrix4 &m){
    memcpy(m_mtx, m.m_mtx, sizeof(float)*16);
}

/** \brief Set this matrix to be an identity matrix.

**/
void Matrix4::Identity(){
	m_mtx[0] = m_mtx[5] = m_mtx[10] = m_mtx[15] = 1.0;
	m_mtx[1] = m_mtx[2] = m_mtx[3] =
	m_mtx[4] = m_mtx[6] = m_mtx[7] =
	m_mtx[8] = m_mtx[9] = m_mtx[11] =
	m_mtx[12] = m_mtx[13] = m_mtx[14] = 0.0;
}




/** \brief Get a float array that represents a matrix.

    The matrix is a float[16] array, and is organised and ready to be used
    within OpenGL.


**/
const float* Matrix4::toArray() const{
	return m_mtx;
}

/** \brief Set all values in this matrix from an array.
    \param float*
    \warning There are no error check on the array, it has to contins
    16 values. If there are less this method will fail.

**/
void Matrix4::Set(const float *m){
	for(int i=0; i<16; ++i){
		this->m_mtx[i] = m[i];
	}
}


/** \brief Set a value in the matrix.
    \param matrix_index index the value to be changed.
    \param float val the new value.

**/
void Matrix4::Set(matrix_index index, float val){
    m_mtx[index] = val;
}

void Matrix4::Set(int index, float val){
    if( (index >=0) && (index < 16))
        m_mtx[index] = val;
}

/** \brief Assignment operator.

**/
Matrix4& Matrix4::operator=(const Matrix4 &m){
    if( this != &m){
        memcpy(m_mtx, m.m_mtx, sizeof(float)*16);
    }
    return *this;
}


/** \brief Get a matrix that contains only the translation.

**/
Matrix4 Matrix4::GetTranslateMatrix() const{
    Matrix4 m;
    m.Set(_41, m_mtx[_41] );
    m.Set(_42, m_mtx[_42] );
    m.Set(_43, m_mtx[_43] );
    return m;
}


/** \brief Get a matrix that contains only the rotation.

**/
Matrix4 Matrix4::GetRotationMatrix() const{
    Matrix4 m(*this);
    m.Set(_41, 0 );
    m.Set(_42, 0 );
    m.Set(_43, 0 );
    return m;
}


Vector3 Matrix4::GetXaxis() const{
    return Vector3(m_mtx[_11], m_mtx[_12], m_mtx[_13]);
}

Vector3 Matrix4::GetYaxis() const{
    return Vector3(m_mtx[_21], m_mtx[_22], m_mtx[_23]);
}

Vector3 Matrix4::GetZaxis() const{
    return Vector3(m_mtx[_13], m_mtx[_23], m_mtx[_33]);
}

void Matrix4::Transpose(){
    float temp;
    temp = m_mtx[_12];
    m_mtx[_12] = m_mtx[_21];
    m_mtx[_21] = temp;

    temp = m_mtx[_13];
    m_mtx[_13] = m_mtx[_31];
    m_mtx[_31] = temp;

    temp = m_mtx[_14];
    m_mtx[_14] = m_mtx[_41];
    m_mtx[_41] = temp;

    temp = m_mtx[_23];
    m_mtx[_23] = m_mtx[_31];
    m_mtx[_31] = temp;

    temp = m_mtx[_24];
    m_mtx[_24] = m_mtx[_42];
    m_mtx[_42] = temp;

    temp = m_mtx[_34];
    m_mtx[_34] = m_mtx[_43];
    m_mtx[_43] = temp;

}

void Matrix4::DestroyTranslation(){
    m_mtx[_41] = 0.0;
    m_mtx[_42] = 0.0;
    m_mtx[_43] = 0.0;
}

float Matrix4::Determinat() const{
    float det;
    std::cout << "Determinant not implemented" << std::endl;
det = 8;
    return det;
}


/*
void Matrix4::operator*=(const Matrix4 &m){

}*/

Matrix4 Matrix4::operator*(const Matrix4 &m) const{
//    const float *m = this->toArray();
	//float mA = m.toArray();
	/*float result[16];
     for(unsigned char i=0; i<4; i++)
         for(unsigned char j=0; j<4; j++) {
            result[4*i+j] += m_mtx[4*i]   * m.m_mtx[j];
            result[4*i+j] += m_mtx[4*i+1] * m.m_mtx[4+j];
            result[4*i+j] += m_mtx[4*i+2] * m.m_mtx[8+j];
            result[4*i+j] += m_mtx[4*i+3] * m.m_mtx[12+j];
            }
*/
	Matrix4 temp;
	//temp.Set(result);
//	return temp;


	float res[16];

	res[0] = m_mtx[0]* m[0] + m_mtx[4]*m[1] + m_mtx[8]*m[2];
	res[1] = m_mtx[1]*m[0] + m_mtx[5]*m[1] + m_mtx[9]*m[2];
	res[2] = m_mtx[2]*m[0] + m_mtx[6]*m[1] + m_mtx[10]*m[2];
	res[3] = 0;

	res[4] = m_mtx[0]*m[4] + m_mtx[4]*m[5] + m_mtx[8]*m[6];
	res[5] = m_mtx[1]*m[4] + m_mtx[5]*m[5] + m_mtx[9]*m[6];
	res[6] = m_mtx[2]*m[4] + m_mtx[6]*m[5] + m_mtx[10]*m[6];
	res[7] = 0;

	res[8] = m_mtx[0]*m[8] + m_mtx[4]*m[9] + m_mtx[8]*m[10];
	res[9] = m_mtx[1]*m[8] + m_mtx[5]*m[9] + m_mtx[9]*m[10];
	res[10] = m_mtx[2]*m[8] + m_mtx[6]*m[9] + m_mtx[10]*m[10];
	res[11] = 0;

	res[12] = m_mtx[0]*m[12] + m_mtx[4]*m[13] + m_mtx[8]*m[14] + m_mtx[12];
	res[13] = m_mtx[1]*m[12] + m_mtx[5]*m[13] + m_mtx[9]*m[14] + m_mtx[13];
	res[14] = m_mtx[2]*m[12] + m_mtx[6]*m[13] + m_mtx[10]*m[14] + m_mtx[14];
	res[15] = 1;
	//Matrix4 temp;
	temp.Set(res);
	return temp;
}

Matrix4& Matrix4::operator*=(const Matrix4& mtx){
    *this = *this * mtx;
    return *this;
}

Vector3 Matrix4::operator*(const Vector3 &v){
	Vector3 res;
	const float *t = v.toArray();
	int n=4;
	res[0] = m_mtx[RowCol(0, 0)] * t[0] + m_mtx[RowCol(0, 1)] * t[1] + m_mtx[RowCol(0, 2)] * t[2] + (n == 4 ? m_mtx[RowCol(0, 3)] * 1 : 0);
	res[1] = m_mtx[RowCol(1, 0)] * t[0] + m_mtx[RowCol(1, 1)] * t[1] + m_mtx[RowCol(1, 2)] * t[2] + (n == 4 ? m_mtx[RowCol(1, 3)] * 1 : 0);
	res[2] = m_mtx[RowCol(2, 0)] * t[0] + m_mtx[RowCol(2, 1)] * t[1] + m_mtx[RowCol(2, 2)] * t[2] + (n == 4 ? m_mtx[RowCol(2, 3)] * 1 : 0);

	// 4th coordinate ignored

	return res;
}

float& Matrix4::operator[](int index){
	   assert(index >= 0 && index <= 15);
	   return m_mtx[index];
}

float Matrix4::operator[](int index) const{
	   assert(index >= 0 && index <= 15);
	   return m_mtx[index];
}

	// helper functions


int Matrix4::RowCol(int i, int j) const{
	return  i + j*4;
}



const Matrix4 Matrix4::Inverse() const{
	float  det, invDet;

	// 2x2 sub-determinants required to calculate 4x4 determinant
	float  det2_01_01 = m_mtx[0] * m_mtx[5] - m_mtx[1] * m_mtx[4];
	float det2_01_02 = m_mtx[0] * m_mtx[6] - m_mtx[2] * m_mtx[4];
	float det2_01_03 = m_mtx[0] * m_mtx[7] - m_mtx[3] * m_mtx[4];
	float det2_01_12 = m_mtx[1] * m_mtx[6] - m_mtx[2] * m_mtx[5];
	float det2_01_13 = m_mtx[1] * m_mtx[7] - m_mtx[3] * m_mtx[5];
	float det2_01_23 = m_mtx[2] * m_mtx[7] - m_mtx[3] * m_mtx[6];

	// 3x3 sub-determinants required to calculate 4x4 determinant
	float det3_201_012 = m_mtx[8] * det2_01_12 - m_mtx[9] * det2_01_02 + m_mtx[10] * det2_01_01;
	float det3_201_013 = m_mtx[8] * det2_01_13 - m_mtx[9] * det2_01_03 + m_mtx[11] * det2_01_01;
	float det3_201_023 = m_mtx[8] * det2_01_23 - m_mtx[10] * det2_01_03 + m_mtx[11] * det2_01_02;
	float det3_201_123 = m_mtx[9] * det2_01_23 - m_mtx[10] * det2_01_13 + m_mtx[11] * det2_01_12;

	det = ( - det3_201_123 * m_mtx[12] + det3_201_023 * m_mtx[13] - det3_201_013 * m_mtx[14] + det3_201_012 * m_mtx[15] );

	/*if ( fabs( det ) < EPSILON_E6 ) {
		return false;
	}*/

	invDet = 1.0f / det;

	// remaining 2x2 sub-determinants
	float det2_03_01 = m_mtx[0] * m_mtx[13] - m_mtx[1] * m_mtx[12];
	float det2_03_02 = m_mtx[0] * m_mtx[14] - m_mtx[2] * m_mtx[12];
	float det2_03_03 = m_mtx[0] * m_mtx[15] - m_mtx[3] * m_mtx[12];
	float det2_03_12 = m_mtx[1] * m_mtx[14] - m_mtx[2] * m_mtx[13];
	float det2_03_13 = m_mtx[1] * m_mtx[15] - m_mtx[3] * m_mtx[13];
	float det2_03_23 = m_mtx[2] * m_mtx[15] - m_mtx[3] * m_mtx[14];

	float det2_13_01 = m_mtx[4] * m_mtx[13] - m_mtx[5] * m_mtx[12];
	float det2_13_02 = m_mtx[4] * m_mtx[14] - m_mtx[6] * m_mtx[12];
	float det2_13_03 = m_mtx[4] * m_mtx[15] - m_mtx[7] * m_mtx[12];
	float det2_13_12 = m_mtx[5] * m_mtx[14] - m_mtx[6] * m_mtx[13];
	float det2_13_13 = m_mtx[5] * m_mtx[15] - m_mtx[7] * m_mtx[13];
	float det2_13_23 = m_mtx[6] * m_mtx[15] - m_mtx[7] * m_mtx[14];

	// remaining 3x3 sub-determinants
	float det3_203_012 = m_mtx[8] * det2_03_12 - m_mtx[9] * det2_03_02 + m_mtx[10] * det2_03_01;
	float det3_203_013 = m_mtx[8] * det2_03_13 - m_mtx[9] * det2_03_03 + m_mtx[11] * det2_03_01;
	float det3_203_023 = m_mtx[8] * det2_03_23 - m_mtx[10] * det2_03_03 + m_mtx[11] * det2_03_02;
	float det3_203_123 = m_mtx[9] * det2_03_23 - m_mtx[10] * det2_03_13 + m_mtx[11] * det2_03_12;

	float det3_213_012 = m_mtx[8] * det2_13_12 - m_mtx[9] * det2_13_02 + m_mtx[10] * det2_13_01;
	float det3_213_013 = m_mtx[8] * det2_13_13 - m_mtx[9] * det2_13_03 + m_mtx[11] * det2_13_01;
	float det3_213_023 = m_mtx[8] * det2_13_23 - m_mtx[10] * det2_13_03 + m_mtx[11] * det2_13_02;
	float det3_213_123 = m_mtx[9] * det2_13_23 - m_mtx[10] * det2_13_13 + m_mtx[11] * det2_13_12;

	float det3_301_012 = m_mtx[12] * det2_01_12 - m_mtx[13] * det2_01_02 + m_mtx[14] * det2_01_01;
	float det3_301_013 = m_mtx[12] * det2_01_13 - m_mtx[13] * det2_01_03 + m_mtx[15] * det2_01_01;
	float det3_301_023 = m_mtx[12] * det2_01_23 - m_mtx[14] * det2_01_03 + m_mtx[15] * det2_01_02;
	float det3_301_123 = m_mtx[13] * det2_01_23 - m_mtx[14] * det2_01_13 + m_mtx[15] * det2_01_12;

	float m[16];
	m[0] =	- det3_213_123 * invDet;
	m[4] = + det3_213_023 * invDet;
	m[8] = - det3_213_013 * invDet;
	m[12] = + det3_213_012 * invDet;

	m[1] = + det3_203_123 * invDet;
	m[5] = - det3_203_023 * invDet;
	m[9] = + det3_203_013 * invDet;
	m[13] = - det3_203_012 * invDet;

	m[2] = + det3_301_123 * invDet;
	m[6] = - det3_301_023 * invDet;
	m[10] = + det3_301_013 * invDet;
	m[14] = - det3_301_012 * invDet;

	m[3] = - det3_201_123 * invDet;
	m[7] = + det3_201_023 * invDet;
	m[11] = - det3_201_013 * invDet;
	m[15] = + det3_201_012 * invDet;

	Matrix4 result;
	result.Set(m);

	return result;
}

/*void Matrix4::BuildperspectiveProjectionMatrix(float left, float right, float bottom,
		float top, float nearval, float farval ){

	float x, y, a,b,c,d;

	x = (2.0 * nearval ) / (right - left);
	y = (2.0 * nearval) / (top - bottom);
	a = (right + left) / ( right - left);
	b = (top + bottom) / ( top - bottom);

	if( farval >= INFINITY){
		c = -1.0;
		d = -2.0 * nearval;
	}else{
		c = -(farval + nearval) / (farval - nearval);
		d = -(2.0 * farval * nearval) / (farval - nearval);
	}

	this->m_mtx[0] = x;
	this->m_mtx[1] = 0;
	this->m_mtx[2] = 0;
	this->m_mtx[3] = 0;
	this->m_mtx[4] = 0;
	this->m_mtx[5] = y;
	this->m_mtx[6] = 0;
	this->m_mtx[7] = 0;
	this->m_mtx[8] = a;
	this->m_mtx[9] = b;
	this->m_mtx[10] = c;
	this->m_mtx[11] = -1;
	this->m_mtx[12] = 0;
	this->m_mtx[13] = 0;
	this->m_mtx[14] = d;
	this->m_mtx[15] = 0;

}*/


Quaternion Matrix4::toQuaternion() const{
	Quaternion res;
	float s, t;
	t = 1 + m_mtx[0] + m_mtx[5] + m_mtx[10];
	if(t > EPSILON_E6){
		s = sqrt(t) * 2;
		res.m_x = (m_mtx[9] - m_mtx[6] ) / s;
		res.m_y = (m_mtx[2] - m_mtx[8] ) / s;
		res.m_z = (m_mtx[4] - m_mtx[1] ) / s;
		res.m_w = 0.25 * s;
	}else{
		if( (m_mtx[0] > m_mtx[5]) && (m_mtx[0] > m_mtx[10] ) ){
			s = sqrt(1.0 + m_mtx[0] - m_mtx[5] - m_mtx[10] ) *2.0;
			res.m_x = 0.25 * s;
			res.m_y = ( m_mtx[4] + m_mtx[1] ) / s;
			res.m_z = ( m_mtx[2] + m_mtx[8] ) / s;
			res.m_w = ( m_mtx[6] - m_mtx[9] ) / s;
		}else if( m_mtx[5] > m_mtx[10]){
			s = sqrt(1.0 + m_mtx[5] - m_mtx[0] - m_mtx[10] ) *2.0;
			res.m_x = (m_mtx[4] + m_mtx[1] ) / s;
			res.m_y = 0.25 * s;
			res.m_z = (m_mtx[9] + m_mtx[6] ) / s;
			res.m_w = (m_mtx[2] -m_mtx[8] ) / s;
		}else{
			s = sqrt(1.0 + m_mtx[10] - m_mtx[0] - m_mtx[5] ) *2.0;
			res.m_x = (m_mtx[2] + m_mtx[8] ) / s;
			res.m_y = (m_mtx[9] + m_mtx[6] ) / s;
			res.m_z = 0.25 * s;
			res.m_w = (m_mtx[4] - m_mtx[1] ) / s;
		}
	}
	return res;
}

Vector3 Matrix4::GetTranslationVector() const{
	Vector3 res(m_mtx[12], m_mtx[13], m_mtx[14] );
	return res;
}

void Matrix4::SetTranslateVector(const Vector3 &vcT){
	m_mtx[12] = vcT[0];
	m_mtx[13] = vcT[1];
	m_mtx[14] = vcT[2];
}

Vector3 Matrix4::GetDirection() const{
    return Vector3(m_mtx[_31], m_mtx[_32], m_mtx[_33]);
    //return Vector3(m_mtx[_13], m_mtx[_23], m_mtx[_33]);
}

Matrix4 Matrix4::operator+(const Matrix4& m) const{
    Matrix4 res;
    for(int i=0; i<16; i++){
        res.Set( i, m_mtx[i] + m[i] );
    }
    return res;
}

std::ostream &operator<< (std::ostream &out, const Matrix4 &mt){
    out << "| " << mt[_11] << " " << mt[_21] << " " << mt[_31] << " " << mt[_41] << "|" << std::endl;
    out << "| " << mt[_12] << " " << mt[_22] << " " << mt[_32] << " " << mt[_42] << "|" << std::endl;
    out << "| " << mt[_13] << " " << mt[_23] << " " << mt[_33] << " " << mt[_43] << "|" << std::endl;
    out << "| " << mt[_14] << " " << mt[_24] << " " << mt[_34] << " " << mt[_44] << "|" << std::endl;

    return out;
}

}; // end namespace alice
