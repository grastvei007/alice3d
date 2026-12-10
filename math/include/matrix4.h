/*
 * Matrix4.h
 *
 *  Created on: Apr 4, 2009
 *      Author: steini
 */

#ifndef MATRIX4_H_
#define MATRIX4_H_

#include <memory.h>
#include <ostream>

#include <math.h>

#include "vector.h"

namespace alice{

class Quaternion;
class Vector3;

enum matrix_index{
    _11 = 0, _21 = 4, _31 = 8, _41 = 12,
    _12 = 1, _22 = 5, _32 = 9, _42 = 13,
    _13 = 2, _23 = 6, _33 = 10, _43 = 14,
    _14 = 3, _24 = 7, _34 = 11, _44 = 15
};

/** \class Matrix4
    \brief Holds a 4x4 Matrix.


    | _11 _21 _31 _41 |
    | _12 _22 _32 _42 |
    | _13 _23 _33 _43 |
    | _14 _24 _34 _44 |


**/
class Matrix4 {
public:
	Matrix4();
	Matrix4(const Matrix4 &m);
	virtual ~Matrix4();

	void Set(const float *m);
	void Set(matrix_index, float val);
	void Set(int index, float val);

	void Identity();
	const float* toArray() const;
	Quaternion toQuaternion() const;
	void SetTranslateVector(const Vector3 &v);
	Vector3 GetTranslationVector() const;
	Vector3 GetDirection() const;

	Matrix4 GetTranslateMatrix() const;
	Matrix4 GetRotationMatrix() const;

	void Transpose();
	void DestroyTranslation();
	float Determinat() const;

	Vector3 GetXaxis() const;
	Vector3 GetYaxis() const;
	Vector3 GetZaxis() const;


	const Matrix4 Inverse() const;
	int RowCol(int i, int j) const;

	// operator.
	Matrix4& 	operator =  (const Matrix4 &m);
	Matrix4		operator *  (float f) const;
	//Matrix4&	operator *= (float f);
	Vector3		operator *  (const Vector3 &v);
	Matrix4 	operator *  (const Matrix4 &m) const;
	Matrix4&	operator *=	(const Matrix4 &m);

    float& 		operator [] (int index);
    float 		operator [] (int index) const;


    Matrix4	 	operator +  (const Matrix4& mtx) const;
   // Matrix4&	operator += (const Matrix4& mtx);
    Matrix4		operator -  (const Matrix4& _mtx) const;
   // Matrix4&	operator -= (const Matrix4& _mtx);

    friend std::ostream &operator<< (std::ostream &out, const Matrix4 &mt);
private:
	float m_mtx[16];
};

}; // end namespace alice

#endif /* MATRIX4_H_ */
