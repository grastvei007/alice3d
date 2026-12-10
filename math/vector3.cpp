/*
 * =====================================================================================
 *
 *       Filename:  Vector3.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/06/2009 02:48:32 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include "include/vector.h"
#include "include/matrix4.h"

namespace alice{

Vector3::Vector3(){
    m_v[0] = m_v[1] = m_v[2] = 0.0;
    m_v[3] = 1.0;
}

Vector3::Vector3(float x, float y, float z, float w){
    m_v[0] = x;
    m_v[1] = y;
    m_v[2] = z;
    m_v[3] = w;
}

Vector3::~Vector3(){

}

Vector3::Vector3(const Vector3 &vec){
	   const float *f = vec.toArray();
	   m_v[0] = f[0];
	   m_v[1] = f[1];
	   m_v[2] = f[2];
	   m_v[3] = f[3];
}

void Vector3::Set(float _x, float _y, float _z, float _w){
   m_v[0] = _x;
   m_v[1] = _y;
   m_v[2] = _z;
   m_v[3] = _w;
}


/* Get the vector length */
float Vector3::GetLength(void) const{
   float  f = (float)sqrt(m_v[0]*m_v[0] + m_v[1]*m_v[1]
               + m_v[2]*m_v[2]);
   return f;
}


float Vector3::GetSqrLength(void) const{
   float  f = (float)(m_v[0]*m_v[0] + m_v[1]*m_v[1]
                   + m_v[2]*m_v[2]);
       return f;
}


/* Change the direction of the vector
*  [1,1,1] -> [-1,-1,-1]*/
void Vector3::Negate(void){
   m_v[0] = -m_v[0];
   m_v[1] = -m_v[1];
   m_v[2] = -m_v[2];

}


/* Normalize this vector */
void Vector3::Normalize(void) {
   float  f = (float)sqrt(m_v[0]*m_v[0] + m_v[1]*m_v[1]
                   + m_v[2]*m_v[2]);
   m_v[0] /= f;
   m_v[1] /= f;
   m_v[2] /= f;
}


/* Calculate the angel between this vector and v */
float Vector3::AngleWith(const Vector3 &v) const{
   return (float)acos( ((*this)*v) / (this->GetLength()*v.GetLength()));
}


//void Difference(const Vector &u, const Vector &v);
/* this vector will be the cross product of u and v */
void Vector3::Cross(const Vector3 &u, const Vector3 &v){
   const float *U = u.toArray();
   const float *V = v.toArray();
   this->m_v[0] = U[1] * V[2] - U[2] * V[1];
   this->m_v[1] = U[2] * V[0] - U[0] * V[2];
   this->m_v[2] = U[0] * V[1] - U[1] * V[0];
   this->m_v[3] = 1.0;

}

const float* Vector3::toArray() const{
   return m_v;
}


/** \brief Swizze z and y component.

**/
void Vector3::SwizzleYZ(){
    float temp = m_v[1];
    m_v[1] = m_v[2];
    m_v[2] = temp;
}

// operators to do math with the vectors
Vector3& Vector3::operator =(const Vector3 &vec){
    if(this != &vec){
            const float *Vec = vec.toArray();
            m_v[0] = Vec[0];
            m_v[1] = Vec[1];
            m_v[2] = Vec[2];
            m_v[3] = Vec[3];
        }

        return *this;
}


Vector3& Vector3::operator += (const Vector3 &vec){
    const float *Vec = vec.toArray();
    m_v[0] += Vec[0];
    m_v[1] += Vec[1];
    m_v[2] += Vec[2];
    return *this;
}


Vector3& Vector3::operator -= (const Vector3 &vec){
    const float *Vec = vec.toArray();
    m_v[0] -= Vec[0];
    m_v[1] -= Vec[1];
    m_v[2] -= Vec[2];
    return *this;
}

Vector3& Vector3::operator *= (const Vector3 &vec){
    const float *Vec = vec.toArray();
    m_v[0] *= Vec[0];
    m_v[1] *= Vec[1];
    m_v[2] *= Vec[2];
    return *this;
}

Vector3& Vector3::operator *= (float f){
    m_v[0] *= f;
    m_v[1] *= f;
    m_v[2] *= f;
    return *this;
}


Vector3& Vector3::operator /= (float f){
    m_v[0] /= f;
    m_v[1] /= f;
    m_v[2] /= f;
    return *this;
}


//scalar product
float Vector3::operator * (const Vector3 &vec) const{
   const float *Vec = vec.toArray();
   return (Vec[0]*m_v[0] + Vec[1]*m_v[1] + Vec[2]*m_v[2]);
}

// multiply constan
Vector3 Vector3::operator * (float f) const{
   return Vector3(m_v[0]*f, m_v[1]*f, m_v[2]*f);
}

/*Vector3 Vector3::operator * (const Vector3 &v){
    return Vector3( m_v[0] * v[0], m_v[1] * v[1], m_v[2] * v[2]);
}*/

Vector3 Vector3::operator + (const Vector3 &vec) const{
   const float *Vec = vec.toArray();
   return Vector3(m_v[0]+Vec[0], m_v[1]+Vec[1], m_v[2]+Vec[2]);

}

Vector3 Vector3::operator + (float f){
    return Vector3(m_v[0] + f, m_v[1] + f, m_v[2] + f);
}

Vector3 Vector3::operator - (const Vector3 &vec) const{
   const float *Vec = vec.toArray();
   return Vector3(m_v[0]-Vec[0], m_v[1]-Vec[1], m_v[2]-Vec[2]);
}
Vector3 Vector3::operator / (float f)const{
   return Vector3(m_v[0]/f, m_v[1]/f, m_v[2]/f);
}

float& Vector3::operator[](int index){
   assert(index >= 0 && index <= 3);
   return m_v[index];
}

float Vector3::operator[](int index) const{
   assert(index >= 0 && index <= 3);
   return m_v[index];
}

Vector3 Vector3::operator * (const Matrix4 &matrix) const{
    Vector3 result(0,0,0,0);
    for(int i=0; i<4; ++i){
        for(int k=0; k<4; ++k){
            result[i] += matrix[k*4 + i] * m_v[k];
        }
    }
    for(int i=0; i<3; ++i){
        result[i] /= result[3];
    }
    result[3] = 1.0;


    return result;
}

bool Vector3::operator==(const Vector3 &v) const{
    if( (v[0] == m_v[0]) && (v[1] == m_v[1]) && (v[2] == m_v[2]))
        return true;
    return false;
}

std::ostream &operator<< (std::ostream &out, const Vector3 &vec){
    out << "[" << vec[0] << ", " << vec[1] << ", " << vec[2] << "]" << std::endl;
    return out;
}

}; // end namespace alice
