/*
 * =====================================================================================
 *
 *       Filename:  ray.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  09/06/2009 09:07:39 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#include "include/ray.h"
#include "include/matrix.h"

namespace alice{

Ray::Ray() : m_vcOrigo(), m_vcDirection(){

}

Ray::Ray(const Vector3 &origin, const Vector3 &dir) :
    m_vcOrigo(origin),
    m_vcDirection(dir)
{
}

Ray::Ray(const Ray &ray) :
    m_vcOrigo(ray.m_vcOrigo),
    m_vcDirection(ray.m_vcDirection)

{

}

Ray::~Ray(){

}

void Ray::Set(const Vector3 &origon, const Vector3 &direction){
    m_vcDirection = direction;
    m_vcOrigo = origon;
}

/** \brief Replocate the location of the ray.

    @param o constant Vector3 referance to a new origo.

    This method will relocate the ray to a new location. The point
    past to this method are the new origo for the ray.

**/
void Ray::SetOrigo(const Vector3 &o){
    m_vcOrigo = o;
}

const Vector3& Ray::GetOrigon() const{
    return m_vcOrigo;
}

const Vector3& Ray::GetDirection() const{
    return m_vcDirection;
}

/** \brief Transform this ray into a local coordinate system.

    @param &m the matrix that describes the coordinate system.

    This method transform the ray into a local coordinate system,
    the system is described by a matrix. The reslut is that the ray is
    now in the model's coordinate system, and ready for colision detection.

**/
void Ray::DeTransform(const Matrix4 &m){

    m_vcOrigo = m_vcOrigo - m.GetTranslationVector();
     Matrix4 invrot = m.GetRotationMatrix().Inverse();
    // apply inverse.
  //  m_vcOrigo = m_vcOrigo * invrot;
    m_vcDirection = invrot  * m_vcDirection;

}


/** \brief Intersection with an aabb.

    @param &aabb An aabb for intersection test.
    @param *t float to return the intersection distance.

**/
bool Ray::Intersects(const Aabb &aabb, float *t) const{
//    bool bInside = true;
    float t0, t1, tmp;
    float tNear = -999999.9f;
    float tFar  =  999999.9f;
    float epsilon = 0.00001f;
    Vector3 MaxT;
    Vector3 minAabb = aabb.GetMin();
    Vector3 maxAabb = aabb.GetMax();

   // first pair of planes
    if (fabs(m_vcDirection[0]) < epsilon) {
        if ( (m_vcOrigo[0] < minAabb[0]) ||
            (m_vcOrigo[0] > maxAabb[0]) )
            return false;
        }
    t0 = (minAabb[0] - m_vcOrigo[0]) / m_vcDirection[0];
    t1 = (maxAabb[0] - m_vcOrigo[0]) / m_vcDirection[0];
    if (t0 > t1) { tmp=t0; t0=t1; t1=tmp; }
    if (t0 > tNear) tNear = t0;
    if (t1 < tFar)  tFar = t1;
    if (tNear > tFar) return false;
    if (tFar < 0) return false;

   // second pair of planes
    if (fabs(m_vcDirection[1]) < epsilon) {
        if ( (m_vcOrigo[1] < minAabb[1]) ||
            (m_vcOrigo[1] > maxAabb[1]) )
            return false;
        }
    t0 = (minAabb[1] - m_vcOrigo[1]) / m_vcDirection[1];
    t1 = (maxAabb[1] - m_vcOrigo[1]) / m_vcDirection[1];
    if (t0 > t1) { tmp=t0; t0=t1; t1=tmp; }
    if (t0 > tNear) tNear = t0;
    if (t1 < tFar)  tFar = t1;
    if (tNear > tFar) return false;
    if (tFar < 0) return false;

   // third pair of planes
    if (fabs(m_vcDirection[2]) < epsilon) {
        if ( (m_vcOrigo[2] < minAabb[2]) ||
            (m_vcOrigo[2] > maxAabb[2] ) )
            return false;
        }
    t0 = (minAabb[2] - m_vcOrigo[2]) / m_vcDirection[2];
    t1 = (maxAabb[2] - m_vcOrigo[2]) / m_vcDirection[2];
    if (t0 > t1) { tmp=t0; t0=t1; t1=tmp; }
    if (t0 > tNear) tNear = t0;
    if (t1 < tFar)  tFar = t1;
    if (tNear > tFar) return false;
    if (tFar < 0) return false;


    if (tNear > 0) { if (t) *t = tNear; }
    else { if (t) *t = tFar; }
    return true;

}

/** \brief Intersection with an aabb within a given distance.

    @param &aabb An Aabb for Intersection test.
    @param L The lenght of the ray.
    @param *t the intersection distance, return value.

**/
bool Ray::Intersects(const Aabb &aabb, float L, float *t) const{
    float t0, t1, tmp, tFinal;
    float tNear = -999999.9f;
    float tFar  =  999999.9f;
    float epsilon = 0.00001f;
    Vector3 MaxT;
    Vector3 minAabb = aabb.GetMin();
    Vector3 maxAabb = aabb.GetMax();

   // first pair of planes
    if (fabs(m_vcDirection[0]) < epsilon) {
        if ( (m_vcOrigo[0] < minAabb[0]) ||
            (m_vcOrigo[0] > maxAabb[0]) )
            return false;
        }
    t0 = (minAabb[0] - m_vcOrigo[0]) / m_vcDirection[0];
    t1 = (maxAabb[0] - m_vcOrigo[0]) / m_vcDirection[0];
    if (t0 > t1) { tmp=t0; t0=t1; t1=tmp; }
    if (t0 > tNear) tNear = t0;
    if (t1 < tFar)  tFar = t1;
    if (tNear > tFar) return false;
    if (tFar < 0) return false;

   // second pair of planes
    if (fabs(m_vcDirection[1]) < epsilon) {
        if ( (m_vcOrigo[1] < minAabb[1]) ||
            (m_vcOrigo[1] > maxAabb[1]) )
            return false;
        }
    t0 = (minAabb[1] - m_vcOrigo[1]) / m_vcDirection[1];
    t1 = (maxAabb[1] - m_vcOrigo[1]) / m_vcDirection[1];
    if (t0 > t1) { tmp=t0; t0=t1; t1=tmp; }
    if (t0 > tNear) tNear = t0;
    if (t1 < tFar)  tFar = t1;
    if (tNear > tFar) return false;
    if (tFar < 0) return false;

   // third pair of planes
    if (fabs(m_vcDirection[2]) < epsilon) {
        if ( (m_vcOrigo[2] < minAabb[2]) ||
            (m_vcOrigo[2] > maxAabb[2] ) )
            return false;
        }
    t0 = (minAabb[2] - m_vcOrigo[2]) / m_vcDirection[2];
    t1 = (maxAabb[2] - m_vcOrigo[2]) / m_vcDirection[2];
    if (t0 > t1) { tmp=t0; t0=t1; t1=tmp; }
    if (t0 > tNear) tNear = t0;
    if (t1 < tFar)  tFar = t1;
    if (tNear > tFar) return false;
    if (tFar < 0) return false;

    if (tNear > 0) tFinal = tNear;
    else tFinal = tFar;

    if (tFinal > L) return false;
        if (t) *t = tFinal;
    return true;
}

/** \brief Intersection test with Obb.

    @param &obb An obb for the test.
    @param *t return value, distance to intersection.

**/
bool Ray::Intersects(const Obb &obb, float *t) const{
    float e, f, t1, t2, temp;
	float tmin = -99999.9;
	float tmax = 99999.9;
	Vector3 vcP = obb.GetPosition().GetTranslationVector() - m_vcOrigo;

	e = obb.GetPosition().GetXaxis() * vcP;
	f = obb.GetPosition().GetXaxis() * m_vcDirection;
	if( fabs(f) > 0.00001){
		t1 = ( e + obb.GetAxis()[0]) /f;
		t2 = ( e - obb.GetAxis()[0]) / f;
		if( t1 > t2 ){
			temp =t1;
			t1=t2;
			t2 = temp;
		}
		if( t1 > tmin)
			tmin = t1;
		if( t2 < tmax)
			tmax = t2;
		if( tmin > tmax )
			return false;
		if( tmax < 0.0)
			return false;
	}
	else if( ((-e - obb.GetAxis()[0] ) > 0.0) || ((-e + obb.GetAxis()[0]) < 0.0) )
		return false;


	e = obb.GetPosition().GetYaxis() * vcP;
	f = obb.GetPosition().GetYaxis() * m_vcDirection;
	if( fabs(f) > 0.00001 ){
		t1 = (e + obb.GetAxis()[1]) / f;
		t2 = (e - obb.GetAxis()[1]) / f;
		if( t1 > t2 ){
			temp = t1;
			t1 = t2;
			t2 = temp;
		}
		if( t1 > tmin)
			tmin = t1;
		if( t2 < tmax)
			tmax = t2;
		if( tmin > tmax)
			return false;
		if( tmax < 0.0)
			return false;
	}
	else if( ((-e - obb.GetAxis()[1]) > 0.0) || ((-e + obb.GetAxis()[1]) < 0.0) )
		return false;


	e = obb.GetPosition().GetZaxis() * vcP;
	f = obb.GetPosition().GetZaxis() * m_vcDirection;
	if( fabs(f) > 0.00001){
		t1 = (e + obb.GetAxis()[2]) / f;
		t2 = (e - obb.GetAxis()[2]) / f;
		if( t1 > t2){
			temp = t1;
			t1 = t2;
			t2 = temp;
		}
		if( t1 > tmin )
			tmin = t1;
		if( t2 < tmax)
			tmax = t2;
		if( tmin > tmax)
			return false;
		if( tmax < 0.0 )
			return false;
	}
	else if( ((-e - obb.GetAxis()[2]) > 0.0) || ((-e + obb.GetAxis()[2]) < 0.0) )
		return false;

	if( tmin > 0.0){
		if(t) *t = tmin;
		return true;
	}
	if(t) *t = tmax;

	return true;
}

/** \brief Intersection test with obb, ray has a defined length.

    @param &obb An obb for the test.
    @param L The length of the ray.
    @param *t return value, the distance to intersection.

**/
bool Ray::Intersects(const Obb &obb, float L, float *t) const{
    float e, f, t1, t2, temp;
	float tmin = -99999.9;
	float tmax = 99999.9;
	Vector3 vcP = obb.GetPosition().GetTranslationVector() - m_vcOrigo;

	e = obb.GetPosition().GetXaxis() * vcP;
	f = obb.GetPosition().GetXaxis() * m_vcDirection;
	if( fabs(f) > 0.00001){
		t1 = ( e + obb.GetAxis()[0]) /f;
		t2 = ( e - obb.GetAxis()[0]) / f;
		if( t1 > t2 ){
			temp =t1;
			t1=t2;
			t2 = temp;
		}
		if( t1 > tmin)
			tmin = t1;
		if( t2 < tmax)
			tmax = t2;
		if( tmin > tmax )
			return false;
		if( tmax < 0.0)
			return false;
	}
	else if( ((-e - obb.GetAxis()[0] ) > 0.0) || ((-e + obb.GetAxis()[0]) < 0.0) )
		return false;


	e = obb.GetPosition().GetYaxis() * vcP;
	f = obb.GetPosition().GetYaxis() * m_vcDirection;
	if( fabs(f) > 0.00001 ){
		t1 = (e + obb.GetAxis()[1]) / f;
		t2 = (e - obb.GetAxis()[1]) / f;
		if( t1 > t2 ){
			temp = t1;
			t1 = t2;
			t2 = temp;
		}
		if( t1 > tmin)
			tmin = t1;
		if( t2 < tmax)
			tmax = t2;
		if( tmin > tmax)
			return false;
		if( tmax < 0.0)
			return false;
	}
	else if( ((-e - obb.GetAxis()[1]) > 0.0) || ((-e + obb.GetAxis()[1]) < 0.0) )
		return false;


	e = obb.GetPosition().GetZaxis() * vcP;
	f = obb.GetPosition().GetZaxis() * m_vcDirection;
	if( fabs(f) > 0.00001){
		t1 = (e + obb.GetAxis()[2]) / f;
		t2 = (e - obb.GetAxis()[2]) / f;
		if( t1 > t2){
			temp = t1;
			t1 = t2;
			t2 = temp;
		}
		if( t1 > tmin )
			tmin = t1;
		if( t2 < tmax)
			tmax = t2;
		if( tmin > tmax)
			return false;
		if( tmax < 0.0 )
			return false;
	}
	else if( ((-e - obb.GetAxis()[2]) > 0.0) || ((-e + obb.GetAxis()[2]) < 0.0) )
		return false;
    if( (tmin > 0.0) && ( tmin <= L) ){
		if(t) *t = tmin;
		return true;
	}
	if( tmax > L)
		return false;
	if(t) *t = tmax;

	return true;
}

/** \brief Assinment operator
**/
Ray& Ray::operator=(const Ray &ray){
    if( this != &ray){
        m_vcOrigo = ray.m_vcOrigo;
        m_vcDirection = ray.m_vcDirection;
    }
    return *this;
}

/** \brief Debug, print information about the ray.

**/
std::ostream &operator<< (std::ostream &out, const Ray &ray){
    out << "Ray origo: " << ray.m_vcOrigo << std::endl
        << "Ray direction: " << ray.m_vcDirection << std::endl;
    return out;
}

}; // end namespace alice

