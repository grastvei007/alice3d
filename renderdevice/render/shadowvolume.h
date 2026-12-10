/*
 * =====================================================================================
 *
 *       Filename:  shadowvolum.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  10/01/2010 06:57:15 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#ifndef SHADOW_VOLUME
#define SHADOW_VOLUME

#include <framework/types.h>

ALICE_BEGIN

class ShadowVolume{
    public:
        ShadowVolume();
        ~ShadowVolume();


        void CalcuShadowVolume();
    private:

};


ALICE_END

#endif
