/*
 * Bitfields.h
 *
 *  Created on: Apr 25, 2009
 *      Author: steini
 */

#ifndef BITFIELDS_H_
#define BITFIELDS_H_

#include <framework/types.h>
#include <iostream>
ALICE_BEGIN

/** \class Bitfields
    \brief Bitwise operators.


**/


class Bitfields{
public:
	Bitfields();
	Bitfields(const Bitfields &f);
	Bitfields(unsigned int i);
	~Bitfields();


	bool CheckFlag(const Bitfields &f) const;
	bool CheckFlag(const unsigned int f) const;

	Bitfields& operator=(const Bitfields &f);
	Bitfields& operator=(unsigned int b);

	Bitfields& operator|=(const Bitfields &b);
	Bitfields& operator&=(const Bitfields &b);
	Bitfields& operator^=(const Bitfields &b);

	Bitfields& operator|=(unsigned int b);
	Bitfields& operator&=(unsigned int b);
	Bitfields& operator^=(unsigned int b);

    Bitfields operator | (const Bitfields &b) const;
    Bitfields operator & (const Bitfields &b) const;
    Bitfields operator ^ (const Bitfields &b) const;

	Bitfields operator | (unsigned int b) const;
	Bitfields operator & (unsigned int b) const;
	Bitfields operator ^ (unsigned int b) const;

    friend std::ostream &operator<< (std::ostream &out, const Bitfields &b);
protected:



private:
	unsigned int m_flag;
};

ALICE_END


#endif /* BITFIELDS_H_ */
