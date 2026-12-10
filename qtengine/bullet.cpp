/*
 * =====================================================================================
 *
 *       Filename:  bullet.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  02/13/2011 02:13:18 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#include "bullet.h"
#include <math/include/vector.h>

Bullet::Bullet() : Cube(){
    SetMaxSpeed(100);
    SetSpeed(50);

}

Bullet::~Bullet(){

}

Bullet::Bullet(const Bullet &b) : Cube(b){
    m_radius = b.m_radius;
}

bool Bullet::Collide(ObjectScene *obj, int *type){
    if( obj->GetObjectId() == 100){ // Bullet
        Bullet *b =dynamic_cast<Bullet*>(obj);
        float dist = m_radius + b->GetCollisionRadius();
        alice::Vector3 l = b->GetPos() - GetPos();
        if( l.GetLength() < dist){
            if( type ) *type = 100;
            std::cout << "coll" << std::endl;
            return true;
        }
    }else if( obj->GetObjectId() == alice::ALICE_CUBE){
        Cube *cube = dynamic_cast<Cube*>(obj);
        float dist = m_radius + cube->GetCollisionRadius();
        //std::cout << dist << std::endl;
        alice::Vector3 l = (cube->GetPos() - GetPos());
        //std::cout << "cube: " << cube->GetPos() << " " << GetPos() << std::endl;
        //std::cout << l.GetLength() << std::endl;
        if( l.GetLength() < dist){
            if( type ) *type = 100;
            std::cout << "coll" << std::endl;
            return true;
        }
    }else{
        //std::cout << "Unhandled collision object! ID(" << obj->GetObjectId() << ")" << std::endl;
    }
    //std::cout << "dlk" << std::endl;
    //std::cout << m_radius << std::endl;
    return false;
}

void Bullet::DoCollide(int type){
    if( type == 200){
        SetSpeed(0);
    }else if( type == alice::ALICE_MD2 ){
        std::cout << "sl" << std::endl;
        SetSpeed(0);
    }
}


