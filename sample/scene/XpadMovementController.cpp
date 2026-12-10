/*
 * =====================================================================================
 *
 *       Filename:  XpadMovementController.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  08/06/2009 08:28:53 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include "sample/scene/XpadMovementController.h"
#include <io/GamePad.h>

#include <iostream>

/*
XpadMovementController::XpadMovementController(const char *device) {
    alice::GamePad *pad = pad->Instance();
    pad->Open(device);

    m_rollScale = m_maxRollSpeed / (float)alice::GamePad::max_range;
    m_yawScale = m_maxYawSpeed / (float)alice::GamePad::max_range;
    m_pitchScale = m_maxPitchSpeed / (float)alice::GamePad::max_range;

    m_velocityScale = m_maxVelocity / (float)alice::GamePad::max_range;
}

XpadMovementController::~XpadMovementController(){

}

void XpadMovementController::Update(float elapsed_time){
    // Read XBOX controller and update movement variables.
    alice::GamePad *pad = pad->Instance();
    pad->Poll();
    // buttons and axes are ready for usage.
    if( pad->ButtonPressed( alice::PAD_UP ) ){
        m_thrust = 1;
        m_velocity = m_maxVelocity;

    }

    if( pad->ButtonPressed( alice::PAD_DOWN ) ){
            m_thrust = -1;
            m_velocity = m_maxVelocity;
    }

    if( !pad->ButtonPressed( alice::PAD_DOWN ) && !pad->ButtonPressed( alice::PAD_UP ) ){
        m_thrust = 0.0;
    }

    //std::cout << m_position << std::endl;

    // Update position through base Update function.
    alice::MovementControllerBase::Update(elapsed_time);
}
*/
