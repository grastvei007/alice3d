/*
 * =====================================================================================
 *
 *       Filename:  types.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  05/24/2009 06:06:44 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef TYPES_H
#define TYPES_H

#include <alice/config/defines.h>
#include <alice/config/compiler.h>
#include <stddef.h>

#include <alice/Bitfields.h>

ALICE_BEGIN


typedef class Bitfields	flag;

class Quaternion;
class Vector3;
class Matrix4;
class Point;



ALICE_END

#endif
