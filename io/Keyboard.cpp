/*
 * Keyboard.cpp
 *
 *  Created on: Apr 24, 2009
 *      Author: steini
 */

#include <alice/IO/Keyboard.h>
#include <iostream>
#include "SDL/SDL.h"

ALICE_BEGIN


Keyboard* Keyboard::m_keyboard = NULL;


Keyboard* Keyboard::Instance(){
	if(!m_keyboard){
		m_keyboard = new Keyboard();
	}
	return m_keyboard;
}

Keyboard::Keyboard(){
	for(int i=0; i<101; ++i){
		m_keys[i] = false;
	}

}

void Keyboard::Reset(){
	for(int i=0; i<101; ++i){
		m_keys[i] = false;
	}
}

void Keyboard::Poll(){
	//Reset();
	SDL_Event event;
	SDL_PollEvent( &event );
	switch(event.type){
		case SDL_KEYDOWN:
			if(event.key.keysym.sym == SDLK_q){
				m_keys[KEY_q] = true;
			}
			if(event.key.keysym.sym == SDLK_w){
				m_keys[KEY_w] = true;
			}
			if(event.key.keysym.sym == SDLK_e){
				m_keys[KEY_e] = true;
			}
			if(event.key.keysym.sym == SDLK_r){
				m_keys[KEY_r] = true;
			}
			if(event.key.keysym.sym == SDLK_t){
				m_keys[KEY_t] = true;
			}
			if(event.key.keysym.sym == SDLK_y){
				m_keys[KEY_y] = true;
			}
			if(event.key.keysym.sym == SDLK_u){
				m_keys[KEY_u] = true;
			}
			if(event.key.keysym.sym == SDLK_i){
				m_keys[KEY_i] = true;
			}
			if(event.key.keysym.sym == SDLK_o){
				m_keys[KEY_o] = true;
			}
			if(event.key.keysym.sym == SDLK_p){
				m_keys[KEY_p] = true;
			}

			if(event.key.keysym.sym == SDLK_a){
				m_keys[KEY_a] = true;
			}
			if(event.key.keysym.sym == SDLK_s){
				m_keys[KEY_s] = true;
			}
			if(event.key.keysym.sym == SDLK_d){
				m_keys[KEY_d] = true;
			}
			if(event.key.keysym.sym == SDLK_f){
				m_keys[KEY_f] = true;
			}
			if(event.key.keysym.sym == SDLK_g){
				m_keys[KEY_g] = true;
			}
			if(event.key.keysym.sym == SDLK_h){
				m_keys[KEY_h] = true;
			}
			if(event.key.keysym.sym == SDLK_j){
				m_keys[KEY_j] = true;
			}
			if(event.key.keysym.sym == SDLK_k){
				m_keys[KEY_k] = true;
			}
			if(event.key.keysym.sym == SDLK_l){
				m_keys[KEY_l] = true;
			}

			if(event.key.keysym.sym == SDLK_z){
				m_keys[KEY_z] = true;
			}
			if(event.key.keysym.sym == SDLK_x){
				m_keys[KEY_x] = true;
			}
			if(event.key.keysym.sym == SDLK_c){
				m_keys[KEY_c] = true;
			}
			if(event.key.keysym.sym == SDLK_v){
				m_keys[KEY_v] = true;
			}
			if(event.key.keysym.sym == SDLK_b){
				m_keys[KEY_b] = true;
			}
			if(event.key.keysym.sym == SDLK_n){
				m_keys[KEY_n] = true;
			}
			if(event.key.keysym.sym == SDLK_m){
				m_keys[KEY_m] = true;
			}

			if(event.key.keysym.sym == SDLK_UP){
				m_keys[KEY_UP] = true;
			}
			if(event.key.keysym.sym == SDLK_DOWN){
				m_keys[KEY_DOWN] = true;
			}
			if(event.key.keysym.sym == SDLK_LEFT){
				m_keys[KEY_LEFT] = true;
			}
			if(event.key.keysym.sym == SDLK_RIGHT){
				m_keys[KEY_RIGHT] = true;
			}

			if(event.key.keysym.sym == SDLK_ESCAPE){
				m_keys[KEY_ESC] = true;
			}
			if(event.key.keysym.sym == SDLK_SPACE){
				m_keys[KEY_SPACE] = true;
			}

			if(event.key.keysym.sym == SDLK_1){
				m_keys[KEY_1] = true;
			}
			if(event.key.keysym.sym == SDLK_2){
				m_keys[KEY_2] = true;
			}
			if(event.key.keysym.sym == SDLK_3){
				m_keys[KEY_3] = true;
			}
			if(event.key.keysym.sym == SDLK_4){
				m_keys[KEY_4] = true;
			}
			if(event.key.keysym.sym == SDLK_5){
				m_keys[KEY_5] = true;
			}
			if(event.key.keysym.sym == SDLK_6){
				m_keys[KEY_6] = true;
			}
			if(event.key.keysym.sym == SDLK_7){
				m_keys[KEY_7] = true;
			}
			if(event.key.keysym.sym == SDLK_8){
				m_keys[KEY_8] = true;
			}
			if(event.key.keysym.sym == SDLK_9){
				m_keys[KEY_9] = true;
			}
			if(event.key.keysym.sym == SDLK_0){
				m_keys[KEY_0] = true;
			}
			//KeyPress( &event.key.keysym );
			break;
        case SDL_KEYUP:
			if(event.key.keysym.sym == SDLK_q){
				m_keys[KEY_q] = false;
			}
			if(event.key.keysym.sym == SDLK_w){
				m_keys[KEY_w] = false;
			}
			if(event.key.keysym.sym == SDLK_e){
				m_keys[KEY_e] = false;
			}
			if(event.key.keysym.sym == SDLK_r){
				m_keys[KEY_r] = false;
			}
			if(event.key.keysym.sym == SDLK_t){
				m_keys[KEY_t] = false;
			}
			if(event.key.keysym.sym == SDLK_y){
				m_keys[KEY_y] = false;
			}
			if(event.key.keysym.sym == SDLK_u){
				m_keys[KEY_u] = false;
			}
			if(event.key.keysym.sym == SDLK_i){
				m_keys[KEY_i] = false;
			}
			if(event.key.keysym.sym == SDLK_o){
				m_keys[KEY_o] = false;
			}
			if(event.key.keysym.sym == SDLK_p){
				m_keys[KEY_p] = false;
			}

			if(event.key.keysym.sym == SDLK_a){
				m_keys[KEY_a] = false;
			}
			if(event.key.keysym.sym == SDLK_s){
				m_keys[KEY_s] = false;
			}
			if(event.key.keysym.sym == SDLK_d){
				m_keys[KEY_d] = false;
			}
			if(event.key.keysym.sym == SDLK_f){
				m_keys[KEY_f] = false;
			}
			if(event.key.keysym.sym == SDLK_g){
				m_keys[KEY_g] = false;
			}
			if(event.key.keysym.sym == SDLK_h){
				m_keys[KEY_h] = false;
			}
			if(event.key.keysym.sym == SDLK_j){
				m_keys[KEY_j] = false;
			}
			if(event.key.keysym.sym == SDLK_k){
				m_keys[KEY_k] = false;
			}
			if(event.key.keysym.sym == SDLK_l){
				m_keys[KEY_l] = false;
			}

			if(event.key.keysym.sym == SDLK_z){
				m_keys[KEY_z] = false;
			}
			if(event.key.keysym.sym == SDLK_x){
				m_keys[KEY_x] = false;
			}
			if(event.key.keysym.sym == SDLK_c){
				m_keys[KEY_c] = false;
			}
			if(event.key.keysym.sym == SDLK_v){
				m_keys[KEY_v] = false;
			}
			if(event.key.keysym.sym == SDLK_b){
				m_keys[KEY_b] = false;
			}
			if(event.key.keysym.sym == SDLK_n){
				m_keys[KEY_n] = false;
			}
			if(event.key.keysym.sym == SDLK_m){
				m_keys[KEY_m] = false;
			}

			if(event.key.keysym.sym == SDLK_UP){
				m_keys[KEY_UP] = false;
			}
			if(event.key.keysym.sym == SDLK_DOWN){
				m_keys[KEY_DOWN] = false;
			}
			if(event.key.keysym.sym == SDLK_LEFT){
				m_keys[KEY_LEFT] = false;
			}
			if(event.key.keysym.sym == SDLK_RIGHT){
				m_keys[KEY_RIGHT] = false;
			}

			if(event.key.keysym.sym == SDLK_ESCAPE){
				m_keys[KEY_ESC] = false;
			}
			if(event.key.keysym.sym == SDLK_SPACE){
				m_keys[KEY_SPACE] = false;
			}

			if(event.key.keysym.sym == SDLK_1){
				m_keys[KEY_1] = false;
			}
			if(event.key.keysym.sym == SDLK_2){
				m_keys[KEY_2] = false;
			}
			if(event.key.keysym.sym == SDLK_3){
				m_keys[KEY_3] = false;
			}
			if(event.key.keysym.sym == SDLK_4){
				m_keys[KEY_4] = false;
			}
			if(event.key.keysym.sym == SDLK_5){
				m_keys[KEY_5] = false;
			}
			if(event.key.keysym.sym == SDLK_6){
				m_keys[KEY_6] = false;
			}
			if(event.key.keysym.sym == SDLK_7){
				m_keys[KEY_7] = false;
			}
			if(event.key.keysym.sym == SDLK_8){
				m_keys[KEY_8] = false;
			}
			if(event.key.keysym.sym == SDLK_9){
				m_keys[KEY_9] = false;
			}
			if(event.key.keysym.sym == SDLK_0){
				m_keys[KEY_0] = false;
			}
			break;
		default:
			break;
	}
}

bool Keyboard::keyPressed(Keys k) const{
	return m_keys[k];
}


// Prevent copy...
Keyboard::Keyboard(const Keyboard &k){

}
void Keyboard::operator=(const Keyboard &k){

}

ALICE_END
