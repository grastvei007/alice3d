/*
 * =====================================================================================
 *
 *       Filename:  linkedlist.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  08/22/2010 12:32:31 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#include<framework/linkedlist.h>

ALICE_BEGIN

template< typename T>
LinkedList<T>::LinkedListNode::LinkedListNode(const T &e, LinkedListNode *prev) : m_data(e), m_prev(prev){

}

template<typename T>
LinkedList<T>::LinkedListNode::LinkedListNode(const T &e, LinkedListNode *prev, LinkedListNode *next) :
    m_data(e),
    m_prev(prev),
    m_next(next){

}


/*
template< typename T>
LinkedList<T>::LinkedListNode& LinkedList<T>::LinkedListNode::InsertNext(LikedList<T>::LinkedListNode *next){


    return *this;
}*/

/*
template< typename T>
LinkedList<T>::LinkeListNode::~LinkedListNode(){

}*/



template< typename T>
LinkedList<T>::LinkedList() : m_root(NULL), m_last(NULL){

}

template< typename T>
LinkedList<T>::~LinkedList(){

}

template< typename T>
void LinkedList<T>::InsertBack(const T &e){
    if(m_root){
        m_last = m_last->InsertNext(new LinkedListNode(e, m_last));
    }else{
        m_root = new LinkedListNode(e, NULL, NULL);
        m_last = m_root;
    }
}

template< typename T>
void LinkedList<T>::InsertFront(const T &e){
    if(m_root){
        LinkedListNode *ptr = new LinkedListNode(e, NULL, m_root);
        m_root = ptr;
    }
    else{
        m_root = new LinkedListNode(e, NULL, NULL);
        m_last = m_root;
    }
}

/*
template< typename T>
T& LinkedList<T>::PopFront(){

}

template< typename T>
T& LinkedList<T>::PopBack(){

}*/



ALICE_END

