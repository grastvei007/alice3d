/*
 * =====================================================================================
 *
 *       Filename:  GamePad.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  07/31/2009 11:37:42 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

 #include <alice/IO/GamePad.h>
 #include <iostream>
 #include <stdio.h>
 #include <stdlib.h>
 #include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

 ALICE_BEGIN

 GamePad* GamePad::m_instance = NULL;

 GamePad::GamePad(){
    for(int i=0; i<10; i++){
        m_buttons[i] = false;
    }

 }

GamePad* GamePad::Instance(){
    if(!m_instance){
        m_instance = new GamePad();
    }

    return m_instance;
}

void GamePad::Open(const char *device){
    if(!device)
        device = "/dev/input/js0"; // try first joystick.
    m_filehandle = open(device, O_RDONLY | O_NONBLOCK);
    std::cout << "fil: " << m_filehandle << std::endl;
}

void GamePad::Release(){

    m_instance = NULL;
}


/**
    Check for event, prosses them and make them ready for use.
**/
void GamePad::Poll(){
    if( ReadEvent() == 1){
        // BUTTONS
        if((int)m_event.type == 1){
           // std::cout << "Button pressed" << std::endl;
           if( (int)m_event.number == 0 ){
               std::cout << "PAD_A" << std::endl;
                if( m_event.value == 0){
                    m_buttons[PAD_A] = false;
                }else{
                    m_buttons[PAD_A] = true;
                }
            }else if((int)m_event.number == 1){
                  //  std::cout << "PAD_B" << std::endl;
                    if( m_event.value == 0){
                        m_buttons[PAD_B] = false;
                    }else{
                        m_buttons[PAD_B] = true;
                    }
            }else if( (int)m_event.number == 2){
                //std::cout << "PAD_BLACK" << std::endl;
                if(m_event.value == 0){
                    m_buttons[PAD_BLACK] = false;
                }else{
                    m_buttons[PAD_BLACK] = true;
                }
            }else if((int)m_event.number == 3){
                //std::cout << "PAD_X" << std::endl;
                if( m_event.value == 0){
                    m_buttons[PAD_X] = false;
                }else{
                    m_buttons[PAD_X] = true;
                }
            }else if( (int)m_event.number == 4 ){
                //std::cout << "PAD_Y" << std::endl;
                if( m_event.value == 0){
                    m_buttons[PAD_Y] = false;
                }else{
                    m_buttons[PAD_Y] = true;
                }
            }else if( (int)m_event.number == 5 ){
                //std::cout << "PAD_WHITE" << std::endl;
                if(m_event.value == 0){
                    m_buttons[PAD_WHITE] = false;
                }else{
                    m_buttons[PAD_WHITE] = true;
                }
            }else if( (int)m_event.number == 6){
                //std::cout << "PAD_START" << std::endl;
                if(m_event.value == 0){
                    m_buttons[PAD_START] = false;
                }else{
                    m_buttons[PAD_START] = true;
                }
            }else if(  (int)m_event.number == 9 ){
                //std::cout << "PAD_BACK" << std::endl;
                if(m_event.value == 0){
                    m_buttons[PAD_BACK] = false;
                }else{
                    m_buttons[PAD_BACK] = true;
                }
            }else{
                std::cout << "Error unbound button on pad: " << (int)m_event.number << std::endl;
            }
        }

        // AXIS
        if( (int)m_event.type == 2){
            //std::cout << "Axis" << (int)m_event.number << std::endl;
            if( (int)m_event.number == 6){
              //  std::cout << m_event.value << std::endl;
                if( m_event.value < 0){
                    m_buttons[PAD_LEFT] = true;
                }else if(m_event.value > 0){
                    m_buttons[PAD_RIGHT] = true;
                }else{
                    m_buttons[PAD_LEFT] = m_buttons[PAD_RIGHT] = false;
                }
            }else if( (int)m_event.number == 7 ){
                //std::cout << m_event.value << std::endl;
                if(m_event.value > 0){
                    m_buttons[PAD_DOWN] = true;
                }else if( m_event.value < 0 ){
                    m_buttons[PAD_UP] = true;
                }else{
                    m_buttons[PAD_UP] = m_buttons[PAD_DOWN] = false;
                }

                // Analog joysticks and triggers
            }else if( (int)m_event.number == 1 ){
                  // std::cout << m_event.value << std::endl;
                   m_axis[PAD_LEFT_UP_DOWN] = m_event.value;

            }else if( (int)m_event.number == 3 ){
                    //std::cout << m_event.value << std::endl;
                    m_axis[PAD_RIGHT_LEFT_RIGHT] = m_event.value;

            }else if( (int)m_event.number == 4 ){
                    m_axis[PAD_RIGHT_UP_DOWN] = m_event.value;
            }else if( (int)m_event.number == 0 ){
                m_axis[PAD_LEFT_LEFT_RIGHT] = m_event.value;

            }else if( (int)m_event.number == 5){
                  //  std::cout << m_event.value << std::endl;
                    m_axis[9] = m_event.value; // right trigger

            }else if( (int)m_event.number == 2){

                m_axis[10] = m_event.value; // left trigger

            }
        }
    }
}

/** \brief Tells if a button is pressed.

    Return true/false
    param the button to be checked.

**/
bool GamePad::ButtonPressed(GAMEPADBUTTON button){
    return m_buttons[button];
}

/** \brief Get value on triggers.


    -(max int) no pressure, (max int) fully pressed.

**/
int GamePad::TriggerLevel(GAMEPADTRIGGERS trigger){
    if( PAD_LEFT_TRIGGER ){
        return m_axis[10];
    }
    return m_axis[9];
}


/** \brief Get values from joysticks.

    The values are in range 0- max (int), where 0 is no motion.

**/
int GamePad::JoystickLevel( GAMEPADJOYSTICK joystick){
    return m_axis[joystick];
}

int GamePad::ReadEvent(){
    int bytes = read(m_filehandle, &m_event, sizeof(struct js_event) );

    if(bytes == sizeof(struct js_event) ){
        return 1;
    }
    return 0;
}

bool GamePad::isActive() const{
    if( m_filehandle < 0)
        return false;
    return true;
}
ALICE_END
