/*
 * =====================================================================================
 *
 *       Filename:  array.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/26/2010 06:16:56 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#ifndef ARRAY_H
#define ARRAY_H

#include <alice/types.h>

ALICE_BEGIN

template <typename T>
class Node{
    friend class array;

    T *node;

};

template <typename T>
class array{
    public:
        array();
        ~array();

        void push_back( T const &e);
        void remove(size_t id);
        bool empty() const;

    private:
        Node<T> ** m_elemnts;
};

ALICE_END
#endif
