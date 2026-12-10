/*
 * =====================================================================================
 *
 *       Filename:  linkedlist.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  08/22/2010 12:31:44 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef LINKED_LIST_HPP
#define LINKED_LIST_HPP

#include<iterator>
#include<framework/types.h>

ALICE_BEGIN

template< typename T, typename T_REF, typename T_PTR> class LinkedListIterator;

template< typename T>
class LinkedList{
    typedef LinkedList<T> _thistype;
    protected:

        class LinkedListNode{
            LinkedListNode(const T &e, LinkedListNode *prev);
            LinkedListNode(const T &e, LinkedListNode *prev, LinkedListNode *next);
           ~LinkedListNode();

            LinkedListNode& InsertNext(LinkedListNode *next){
                if(next != NULL){
                    LinkedListNode *ptr = m_next;
                    m_next = next;
                    next->m_next = ptr;

                }
                return *this;
            }

            private:
                T m_data;
                LinkedListNode *m_next;
                LinkedListNode *m_prev;

        };

    public:
        friend class LinkedListIterator<T, T&, T*>;
        friend class LinkedListIterator<T, const T&, const T*>;
        typedef LinkedListIterator<T, T&, T*> iterator;
        typedef LinkedListIterator<T, const T&, const T*> const_iterator;

        LinkedList();
        ~LinkedList();

        void InsertBack(const T &e);
        void InsertFront(const T &e);
        T& PopFront();
        T& PopBack();


    private:
        LinkedListNode *m_root;
        LinkedListNode *m_last;

};


ALICE_END


#endif

