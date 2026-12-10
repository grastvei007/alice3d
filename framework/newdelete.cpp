/*
 * =====================================================================================
 *
 *       Filename:  newdelete.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  05/22/2009 10:56:43 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#include <framework/NewDelete.h>
//#include <framework/Malloc.h>
#include <iostream>
#include <cstdlib>

ALICE_BEGIN

#if DEBUG
/*
void* operator new(size_t s){
    std::cout << "alsdkj" << std::endl;
    void *r = malloc(s);
    return r;
}*/

/*void *operator new[] (size_t){
    void *d
    return d;
}*/

/*
void operator delete (void *p){
    free(p);
}


void* _debug_new(void *pPointer, size_t size, const char *file, int line){
    std::cout << "DBG new" << std::endl;
    std::cout << sizeof(pPointer) << " "<< size << std::endl;
    DynamicMemoryManager::Instance()->Allocated(size);
   // pPointer = new *pPointer;
    return pPointer;
}

void* _debug_delete(void *pPointer, size_t size, const char *file, int line){
    DynamicMemoryManager::Instance()->Freed(size);

   return (pPointer);
}

DynamicMemoryManager::DynamicMemoryManager(){
    m_allocated = 0;
    m_freed = 0;
}

void DynamicMemoryManager::Allocated(size_t mem){
    m_allocated += mem;
}

void DynamicMemoryManager::Freed(size_t mem){
    m_freed += mem;
}

void DynamicMemoryManager::Statics(){
    std::cout << "Application Memory" << std::endl
        << "Allocated: " << m_allocated << std::endl
        << "Freed: " << m_freed << std::endl
        << "Leak: "<< m_allocated - m_freed << std::endl;
}

#else
*/
#endif

ALICE_END
