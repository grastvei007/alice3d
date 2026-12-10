/*
 * Keyboard.h
 *
 *  Created on: Apr 24, 2009
 *      Author: steini
 */

#ifndef KEYBOARD_H_
#define KEYBOARD_H_
#include <alice/types.h>
#include <alice/IO/Keys.h>

ALICE_BEGIN

/** \class Keyboard
    \brief handled keyboard events with SDL.

    This handler can be used eith a SDL application
    this handler rewquired that SDL is initialized before its use.
    Basic usage:
        Keyboard *keybord = keybord->Instance();
        keybord->Poll();
        if ( keybord->KeyPressed( alice_key_defs) )

    The class is designed with singleton pattern. The example code can
    therfore be used everywere within an application, and the same keyborad is used
    as source.

    \warning This class required SDL to be initialized.

**/
class Keyboard{
public:
	static Keyboard* Instance();

	void Poll();
	bool keyPressed(Keys k) const;
	void Reset();

private:
	Keyboard();
	Keyboard(const Keyboard &k);
	void operator=(const Keyboard &k);


	static Keyboard *m_keyboard;

	bool m_keys[101];
};

ALICE_END

#endif /* KEYBOARD_H_ */
