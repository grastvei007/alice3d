/*
 * =====================================================================================
 *
 *       Filename:  NewDelete.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  05/22/2009 10:57:03 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef NEWDELETE_H
#define NEWDELETE_H

#include <framework/types.h>
#include <memory.h>
#include <new>

ALICE_BEGIN

#if DEBUG
  //  void* operator new(size_t);
//    void *operator new[] (size_t);
//    void operator delete (void *p);
/*
class DynamicMemoryManager{
    public:
        static DynamicMemoryManager* Instance();
        void Allocated(size_t mem);
        void Freed(size_t mem);
        void Statics();

    private:
        DynamicMemoryManager();
       static  DynamicMemoryManager* m_manager;
       size_t m_allocated;
       size_t m_freed;

};

DynamicMemoryManager* DynamicMemoryManager::m_manager = NULL;
DynamicMemoryManager* DynamicMemoryManager::Instance(){
    if(!m_manager){
        m_manager = new DynamicMemoryManager();
    }
    return m_manager;
}

void* _debug_new(void *pPointer, size_t size, const char *file, int line);
void* _debug_delete(void *pPointer, size_t size, const char *file, int line);


#else
*/
#endif
/*

#if DEBUG
// Debug memory allocated with new
#   define NEW(type) \
        (type*)_debug_new( new type, sizeof(type), CURRENT_FILE, CURRENT_LINE)

// Debug arrays allocated with new[]
#define NEW_ARRAY(type, elements) \
        (type*)_debug_new( new type[elements], sizeof(type)*elements, CURRENT_FILE, CURRENT_LINE)

// Debug memory released with delete
#define DELETE(ptr) \
        delete(_debug_delete( (ptr), sizeof(*ptr), CURRENT_FILE, CURRENT_LINE) );


// Release versions..
#else
#   define NEW(type) \
        new type
#   define NEW_ARRAY(type, elements) \
        new type[elements]
#endif
*/




ALICE_END
#endif
