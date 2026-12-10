/*
 * =====================================================================================
 *
 *       Filename:  epsilon.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  12/05/2010 07:22:51 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */
#ifndef EPSILON_H
#define EPSILON_H


namespace alice{

class Epsilon_E4{
    public:
        Epsilon_E4(float val) : m_e(1e-4), m_val(val){}
        Epsilon_E4() : m_e(1e-4), m_val(0.0){}
        ~Epsilon_E4(){};
        void SetVal(float val){ m_val = val;}

        bool operator==(float f){
            if( (f <= (m_val + m_e)) && ( f >= (m_val - m_e)))
                return true;
            return false;
        }
    private:
        float m_e;
        float m_val;

};


}; // end namespace alice
#endif
