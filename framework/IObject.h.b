/*
 * IObject.h
 *
 *  Created on: Apr 24, 2009
 *      Author: steini
 */

#ifndef IOBJECT_H_
#define IOBJECT_H_

#include <alice/Bitfields.h>

ALICE_BEGIN

/** \brief Interface for object 3D objects.
 *
 */

class IObject{
public:
	virtual int Load(const char *filename, Bitfields flags) = 0;
};

ALICE_END
#endif /* IOBJECT_H_ */
