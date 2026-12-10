/*
 * =====================================================================================
 *
 *       Filename:  malloc.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  05/22/2009 10:23:49 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include <alice/Malloc.h>
#include <malloc.h>
#include <iostream>

ALICE_BEGIN

#if DEBUG
    void* _alice_malloc(size_t bytes, const char *file, int line){

        std::cout << "Debug Malloc "  << file  << " " << line << std::endl;

        return malloc(bytes);
    }

    void _alice_free(void *pPointer, const char *file, int line){

        free(pPointer);
    }
#else
    void* _alice_malloc(size_t bytes){


        return malloc(bytes);
    }
    void _alice_free(void *pPointer){

        free(pPointer);
    }


#endif

ALICE_END
