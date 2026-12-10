/*
 * Vector.h
 *
 *  Created on: Apr 4, 2009
 *      Author: steini
 */

#ifndef VECTOR_H_
#define VECTOR_H_

#include <math.h>
#include <assert.h>
#include <math.h>
#include <ostream>

#include "matrix4.h"

namespace alice{

class Matrix4;

/** \struct _vector3
    \brief 3 component vector in C style

**/
typedef struct _vector3{
    float x;
    float y;
    float z;
}Vec3;

/** \struct _vector2
    \brief 2 component vector in C style.

**/
typedef struct _vector2{
    float x;
    float y;
}Vec2;

/** \class Vector
 * \brief A 3dimension vector.
 *
 * A vector design to be used in OpenGL, the data is
 * represented like a vector
 * in OpenGL and the vector has functions to do math.
 */
class Vector3{
public:
    Vector3();
	Vector3(float x, float y, float z, float w=1.0);
    Vector3(const Vector3 &vec);
	~Vector3();

	void Set(float x, float y, float z, float w=1.0);
	float GetLength() const;
	float GetSqrLength() const;

	void Negate();
	void Normalize();
	float AngleWith(const Vector3 &v) const;
	void Cross(const Vector3 &u, const Vector3 &v);
	void SwizzleYZ();


	const float* toArray() const;

	// operators.
	Vector3& operator=(const Vector3 &v);
	Vector3& operator += (const Vector3 &v);
	Vector3& operator -= (const Vector3 &v);
	Vector3& operator *= (const Vector3 &v);
	Vector3& operator *= (float f);
	Vector3& operator /= (float f);

    float operator * (const Vector3 &v) const; ///< \brief Scalar product.
    Vector3 operator * (const Matrix4 &m) const;
    // multiply constant
    Vector3 operator * (float f) const;
    //Vector3 operator * (const Vector3 &v);
    Vector3 operator + (const Vector3 &v) const;
    Vector3 operator + (float f);
    Vector3 operator - (const Vector3 &v) const;
    //Vector3 operator * (const Matrix4 &m) const;
    Vector3 operator / (float f) const;
    float& operator[](int index);
    float operator[](int index) const;

    bool operator==(const Vector3 &v) const;

    friend std::ostream &operator<< (std::ostream &out, const Vector3 &vec);
private:
	float m_v[4]; /**< \brief openGL representation of a vector */


};

}; // end namespace alice

#endif /* VECTOR_H_ */
