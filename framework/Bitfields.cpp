/*
 * Bitfields.cpp
 *
 *  Created on: Apr 25, 2009
 *      Author: steini
 */

#include <framework/Bitfields.h>
ALICE_BEGIN

Bitfields::Bitfields(){
	m_flag = 0;
}

Bitfields::Bitfields(const Bitfields &f){
	m_flag = f.m_flag;
}

Bitfields::Bitfields(unsigned int i) : m_flag(i){

}

Bitfields::~Bitfields(){

}


bool Bitfields::CheckFlag( const Bitfields &f) const{
	return (m_flag & f.m_flag) == f.m_flag;
}

bool Bitfields::CheckFlag( const unsigned int f) const{
    return (m_flag & f ) == f;
}

Bitfields& Bitfields::operator=(const Bitfields &b){
	m_flag = b.m_flag;
	return *this;
}

Bitfields& Bitfields::operator=(unsigned int b){
    m_flag = b;
    return *this;
}

Bitfields Bitfields::operator | (const Bitfields &b1) const{
    return Bitfields( m_flag | b1.m_flag);
}

Bitfields Bitfields::operator & (const Bitfields &b) const{
    return Bitfields( m_flag & b.m_flag );
}

Bitfields Bitfields::operator ^ (const Bitfields &b) const{
    return Bitfields( m_flag ^b.m_flag );
}

Bitfields Bitfields::operator | (unsigned int b) const{
    return Bitfields( m_flag | b);
}

Bitfields Bitfields::operator & (unsigned int b) const{
    return Bitfields( m_flag & b);
}

Bitfields Bitfields::operator ^ (unsigned int b) const{
    return Bitfields( m_flag ^ b);
}

Bitfields& Bitfields::operator |=(unsigned int f){
	m_flag |= f;
	return *this;
}

Bitfields& Bitfields::operator &= (unsigned int b){
    m_flag &= b;
    return *this;
}

Bitfields& Bitfields::operator ^= (unsigned int b){
    m_flag ^= b;
    return *this;
}

Bitfields& Bitfields::operator |= (const Bitfields &b){
    m_flag |= b.m_flag;
    return *this;
}

Bitfields& Bitfields::operator &= (const Bitfields &b){
    m_flag &= b.m_flag;
    return *this;
}

Bitfields& Bitfields::operator ^= (const Bitfields &b){
    m_flag ^= b.m_flag;
    return *this;
}


std::ostream &operator<< (std::ostream &out, const Bitfields &b){
    return out << b.m_flag;
}
ALICE_END

