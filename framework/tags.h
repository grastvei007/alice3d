/*
 * =====================================================================================
 *
 *       Filename:  tags.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  09/06/2009 09:29:06 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#ifndef TAGS_H
#define TAGS_H

#include <alice/types.h>

ALICE_BEGIN

enum tags{
    ON = 0,
    BEHIND = -1,
    IN_FRONT = 1
};

ALICE_END

#endif
