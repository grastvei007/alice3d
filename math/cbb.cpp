/*
 * =====================================================================================
 *
 *       Filename:  cbb.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  11/20/2010 10:02:48 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#include "include/cbb.h"
#include <iostream>

namespace alice{

Cbb::Cbb(const Matrix4 &mtx) : m_position(mtx), m_radius(1){

}

Cbb::Cbb(const Matrix4 &mtx, float r) : m_position(mtx), m_radius(r){

}

Cbb::Cbb(const Cbb& cbb) : m_position(cbb.m_position), m_radius(cbb.m_radius){

}

Cbb::~Cbb(){

}

void Cbb::SetRadius(float r){
    m_radius = r;
}

const Matrix4& Cbb::GetPosition() const{
    return m_position;
}

float Cbb::GetRadius() const{
    return m_radius;
}


bool Cbb::Collide(const Rbb &rbb){
    Matrix4 point = rbb.GetPosition().GetTranslateMatrix().Inverse() *  m_position ; //.GetTranslationVector();
  //  std::cout << point << std::endl;// "=" << m_position.GetTranslationVector() << "-"  << rbb.GetPosition().GetTranslationVector() << std::endl;
    if( rbb.isInside( point.GetTranslationVector())){
        return true;

    }
    return false;;
}


}; // end namespace alice

