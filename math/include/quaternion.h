/*
 * Quaternion.h
 *
 *  Created on: Apr 4, 2009
 *      Author: steini
 */

#ifndef QUATERNION_H_
#define QUATERNION_H_

#include <math.h>
#include "matrix4.h"


namespace alice{


class Quaternion {
public:
	friend class Matrix4;
	Quaternion();
	virtual ~Quaternion();

	/* Make a quaternion from euler angles, 0-360) */
	void MakeFromEuler(float pitch, float yaw, float roll);
	/* Get the rotation matrix for this quaternion */
	void GetRotationMatrix(Matrix4 *pMatrix) const;
	//void GetRotationMatrix3f(Matrix3f *pMatrix3f) const;

	// return a Quaternion that is the inverse of this.
	Quaternion Inverse( void ) const;
	// Invert this Quaternion.
	void InverseSelf(void );

	void Normalize( void );
	float Length() const;

	// Converts the quaternion to matrixes.

	/* operator to multiply two quaternions */
	void operator*=(const Quaternion& q); // Combine two quaternions
	Quaternion& operator=(const Quaternion &q);

private:
	float m_w, m_x, m_y, m_z;
};

}; // end namespace alice

#endif /* QUATERNION_H_ */
