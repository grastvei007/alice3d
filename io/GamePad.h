/*
 * =====================================================================================
 *
 *       Filename:  GamePad.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  07/31/2009 11:38:10 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#ifndef GAMEPAD_H
#define GAMEPAD_H

#include <framework/types.h>

ALICE_BEGIN

enum event_type{
    BUTTON_ACTIVE = 1,
    AXIS_ACTIVE = 2
};

struct js_event {
	unsigned int time;	/* event timestamp in milliseconds */
	short value;   /* value */
	unsigned char type;     /* event type */
	unsigned char number;   /* axis/button number */
};

struct wwvi_js_event {
	int button[11];
	int stick_x;
	int stick_y;
};

enum GAMEPADBUTTON{
    PAD_Y,
    PAD_X,
    PAD_B,
    PAD_A,
    PAD_BLACK,
    PAD_WHITE,
    PAD_BACK,
    PAD_START,
    PAD_LEFT,
    PAD_RIGHT,
    PAD_UP,
    PAD_DOWN
};

enum GAMEPADJOYSTICK{

    PAD_LEFT_UP_DOWN,
    PAD_LEFT_LEFT_RIGHT,
    PAD_RIGHT_UP_DOWN,
    PAD_RIGHT_LEFT_RIGHT
};

enum GAMEPADTRIGGERS{
    PAD_LEFT_TRIGGER,
    PAD_RIGHT_TRIGGER
};

class GamePad{
    public:
        static GamePad* Instance();

        void Open(const char *device);
        void Release();

        void Poll();
        bool ButtonPressed(GAMEPADBUTTON );
        int TriggerLevel(GAMEPADTRIGGERS );
        int JoystickLevel( GAMEPADJOYSTICK);

        static const int max_range = 32767;
        static const int min_range = -32767;

        bool isActive() const;

    private:
        GamePad();
        GamePad(const GamePad &);
        GamePad& operator=(const GamePad&);

        int ReadEvent();

    private:

        static GamePad* m_instance;

        int m_filehandle;
        struct js_event m_event;
        bool m_buttons[12];
        int m_axis[10]; // analog


};

ALICE_END

#endif
