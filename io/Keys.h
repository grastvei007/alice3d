/*
 * Keys.h
 *
 *  Created on: Apr 24, 2009
 *      Author: steini
 */

#ifndef KEYS_H_
#define KEYS_H_
#include <framework/types.h>

ALICE_BEGIN

typedef enum keys_type{
	KEY_q, KEY_w, KEY_e, KEY_r, KEY_t, KEY_y, KEY_u, KEY_i, KEY_o, KEY_p,
	KEY_a, KEY_s, KEY_d, KEY_f, KEY_g, KEY_h, KEY_j, KEY_k, KEY_l,
	KEY_z, KEY_x, KEY_c, KEY_v, KEY_b, KEY_n, KEY_m,
	KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT,
	KEY_ESC, KEY_SPACE,
	KEY_1, KEY_2, KEY_3, KEY_4, KEY_5, KEY_6, KEY_7, KEY_8, KEY_9, KEY_0
}Keys;

ALICE_END

#endif /* KEYS_H_ */
