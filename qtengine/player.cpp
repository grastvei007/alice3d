/*
 * =====================================================================================
 *
 *       Filename:  player.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  01/18/2011 05:16:10 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company

 * =====================================================================================
 */

#include "player.h"
#include "bullet.h"
#include "scene.h"
#include <renderdevice/RenderDevice.hpp>
#include <renderdevice/modelmanager.h>

Player::Player(){

    m_fireDelay = 5.0;
    m_gamepad = m_gamepad->Instance();
    m_gamepad->Open(NULL);
    m_controller = new alice::MovementController3DXbox();
    if( !m_gamepad->isActive() ){
        std::cout << "alsdkfjl" << std::endl;
        m_gamepad->Release();
        delete m_gamepad;
        m_gamepad = NULL;
        //m_controller = new MovementController3D();
    }else{
        /*m_controller->SetPosition(0,5,500);
        m_controller->SetMaxSpeed(100);
        m_controller->SetMaxRotation(2.0,2.0,2.0);*/
    }

    m_controller->SetPosition(0,280,500);
    m_controller->SetRotation(-1.57,0,0);
    m_controller->SetRotation(0,0,1.5);
    m_controller->SetMaxSpeed(100);
    m_controller->SetMaxRotation(2.0,2.0,2.0);
    m_keyboard = m_keyboard->Instance();
}

Player::~Player(){
    if( m_controller ) delete m_controller;
}

const alice::Vector3& Player::GetPosition() const{
    //Matrix4 m;
    return m_controller->GetPos();
}

const alice::Matrix4& Player::GetView() const{
    return m_controller->GetRotation();
}

void Player::Update(float elapsed_time){
    m_fireDelay -= elapsed_time;
    m_controller->SetSpeed(0.0);
    m_controller->SetRotationSpeedX(0.0);
    m_controller->SetRotationSpeedZ(0.0);
    m_controller->SetRotationSpeedY(0.0);

    if(m_gamepad){
        m_gamepad->Poll();
        m_controller->SetRotationSpeedY( m_gamepad->JoystickLevel( alice::PAD_LEFT_UP_DOWN ) );
        m_controller->SetRotationSpeedZ( m_gamepad->JoystickLevel( alice::PAD_LEFT_LEFT_RIGHT));
        m_controller->SetSpeed( -m_gamepad->JoystickLevel( alice::PAD_RIGHT_UP_DOWN));
    }else{
       // std::cout << "No gamepad" << std::endl;
    }
   // m_keyboard->Poll();

    if(m_keyboard->keyPressed( alice::KEY_UP ) ){
        m_controller->SetSpeed(32000.0);
    }
    if( m_keyboard->keyPressed( alice::KEY_DOWN ) ){
        m_controller->SetSpeed(-32000.0);
    }
    if( m_keyboard->keyPressed( alice::KEY_SPACE ) ){
        m_controller->SetSpeed(0.0);
        m_controller->SetRotationSpeedX(0.0);
        m_controller->SetRotationSpeedY(0.0);
    }
    if( m_keyboard->keyPressed( alice::KEY_LEFT )){
        m_controller->SetRotationSpeedZ( -32000 );
    }
    if( m_keyboard->keyPressed( alice::KEY_RIGHT)){
        m_controller->SetRotationSpeedZ(32000);
    }
    if( m_keyboard->keyPressed( alice::KEY_a )){
        if( m_fireDelay < 0.0){
            Fire();
            m_fireDelay = 5.0;
        }
    }
    if( m_keyboard->keyPressed( alice::KEY_w)){
        m_controller->SetRotationSpeedX(32000);
        //m_controller->SetRotationSpeedY(-32000);
    }
    if( m_keyboard->keyPressed( alice::KEY_s )){
        m_controller->SetRotationSpeedX(-32000);
       // m_controller->SetRotationSpeedY(32000);
    }

    if( m_keyboard->keyPressed( alice::KEY_b )){
        std::cout << m_controller->GetPosition() << std::endl;
    }
    m_controller->Update(elapsed_time);

    //std::cout << m_controller->GetPosition() * m_controller->GetView() << std::endl;
}
void Player::Draw(){

}

void Player::SetRenderID(int id){

}

int Player::GetRenderID(){
    return -1;
}

bool Player::Collide(const alice::Ray &ray, int *type){
    return false;
}

void Player::DoCollide(int type){

}

void Player::Force(const alice::Vector3 &force){
    m_controller->AddForce(force);
}

alice::Ray Player::GetRay() const{
    return m_controller->GetRay();
}

void Player::SetPosition(const alice::Vector3 &pos){
    m_controller->SetPosition(pos[0], pos[1], pos[2]);
}

void Player::Fire(){
    Bullet bullet;
    alice::Vector3 pos = m_controller->GetPos();
    bullet.Cube::SetPosition( pos[0], pos[1], pos[2] );

    bullet.Cube::SetRotation( m_controller->GetRotation() );
    alice::RenderDevice *rd = rd->Instance();
    int id = rd->GetModelManager()->AddModel( bullet );
    bullet.SetRenderId( id);
    bullet.SetObjectID(100);
    Scene *scene = scene->Instance();
    scene->Insert( &bullet );
}
