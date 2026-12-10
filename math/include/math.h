/*
 * =====================================================================================
 *
 *       Filename:  math.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  05/24/2009 06:32:05 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef MATH_H
#define MATH_H

#include <math.h>

namespace alice{
// constants

/*! \def PI
 * \brief constant for pi
 * */
#define PI 				((float)3.141592654)
/** \def PI2
 * \brief constanf for 2*PI
 * */
#define PI2				((float)6.283185307)
/** \def PI_DIV_2
 * \brief constan for PI/2
 */
#define PI_DIV_2		((float)1.570796327)

//#define INFINITY		((float)10000000.0) // large value used for infinity

// epsilon values
/** \brief Error constant, e10-4 **/
#define EPSILON_E4		((float)1E-4)
/** \brief Error constant, e10-5 **/
#define EPSILON_E5		((float)1E-5)
/** \brief Error constant e10-6 **/
#define EPSILON_E6		((float)1E-6)



// math macros
/** \def DEG_TO_RAD(arg)
 * \brief Converts between degrees and radians
 * */
#define DEG_TO_RAD(ang) ((ang)*PI/180.0)
/** \def RAD_TO_DEG(arg)
 * \brief Converts between radians and degrees
 * */
#define RAD_TO_DEG(rad)	((rad)*180.0/PI)
/** \brief get a random number in range [x, y] **/
#define RAND_RANGE( x, y)	( (x) + (rand()%((y)-(x)+1)));

}; //end namespace alice

#endif
