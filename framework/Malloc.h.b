/*
 * =====================================================================================
 *
 *       Filename:  Malloc.h
 *
 *    Description: Debug for malloc.
 *
 *        Version:  1.0
 *        Created:  05/22/2009 10:21:34 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef MALLOC_H
#define MALLOC_H

#include <alice/types.h>

ALICE_BEGIN

#if DEBUG
    void* _alice_malloc(size_t bytes, const char *file, int line);
    void _alice_free(void *pPointer, const char *file, int line);
#else
    void* _alice_malloc(size_t bytes);
    void _alice_free(void *pPointer);

#endif

// define usage.
#if DEBUG
    #define alice_malloc(bytes) (_alice_malloc(bytes, CURRENT_FILE, CURRENT_LINE) )
    #define alice_free(pPointer) (_alice_free(pPointer, CURRENT_FILE, CURRENT_LINE) )
#else
    #define alice_malloc(bytes) (_alice_malloc(bytes) )
    #define alice_free(pPointer) (_alice_free(pPointer) )
#endif

ALICE_END

#endif
