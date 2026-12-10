/*
 * =====================================================================================
 *
 *       Filename:  lifetime.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  07/30/2010 11:51:40 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */
#ifndef LIFETIME_H
#define LIFETIME_H

#include <framework/types.h>
#include <iterator>

ALICE_BEGIN


template<typename T, typename T_REF, typename T_PTR> class LifetimeIterator;


template <typename T>
class Lifetime{
    public:
        Lifetime();
        ~Lifetime();

    protected:
        struct Node{
            T data;
            Node *next;
            Node( const T &e) : data(e), next(NULL){};
            operator T() {return data;}

        };



    private:
        float          m_defaulttime;



};



ALICE_END

#endif
