/*
 * =====================================================================================
 *
 *       Filename:  cbb.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  11/20/2010 10:02:22 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef CBB_H
#define CBB_H

#include "matrix.h"
#include "rbb.h"

namespace alice{

class Rbb;

class Cbb{
    public:
        Cbb(const Matrix4 &m);
        Cbb(const Matrix4 &m, float r);
        Cbb(const Cbb &cbb);
        ~Cbb();
        void SetRadius(float r);

        const Matrix4&  GetPosition() const;
        float           GetRadius() const;

        // collision
        bool Collide(const Rbb &rbb);

       // float GetRadius() const;
    private:
        Cbb& operator=(const Cbb &cbb);
        const Matrix4 &m_position;
        float           m_radius;

};

}; // end namespace alice

#endif

