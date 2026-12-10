/*
 * Timer.h
 *
 *  Created on: Apr 24, 2009
 *      Author: steini
 */

#ifndef TIMER_H_
#define TIMER_H_

#include <framework/types.h>


ALICE_BEGIN

/** \class Timer
    \brief A timer to keep track of time.

    The timer is acurate in usecond. And it is possible to get the time in seconds,
    this is a better unit since everything is usually based on movement in seconds.

    When the timer is started it is possible to get the time since it was started, and
    the time from last call to a function that return the time from last call.

**/
class Timer{
public:
	Timer();
	~Timer();
	void Start();
	void Stop();

	long TimeFromLast_usec() ;
	float TimeFromLast_sec();

    long ElapsedTime_usec() ;
    float ElapsedTime_sec();

private:
   // timeval m_starttime;
    //timeval m_stoptime;
	//long m_elapsedTime_usec;
	//long m_timefromlast_usec;
	long m_start_usec;
	long m_stop_usec;
	bool m_stop;

    void Calc();


};

ALICE_END
#endif /* TIMER_H_ */
