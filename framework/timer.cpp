/*
 * Timer.cpp
 *
 *  Created on: Apr 24, 2009
 *      Author: steini
 */

#include <framework/timer.h>
#include <sys/time.h>
#include <iostream>

ALICE_BEGIN

Timer::Timer(){
//	m_elapsedTime_usec = 0;
	m_stop = true;
}

Timer::~Timer(){

}

/** \brief Start the timer.

**/
void Timer::Start(){
	//m_elapsedTime_usec = 0;
	m_stop = false;
    timeval m_starttime;
	gettimeofday(&m_starttime, NULL);

	m_start_usec = (m_starttime.tv_sec *1000000) + ((int)m_starttime.tv_usec);
}


/** \brief Stop the timer.

**/
void Timer::Stop(){
    timeval m_stoptime;
    gettimeofday( &m_stoptime, NULL);
     m_stop_usec = (m_stoptime.tv_sec * 1000000) + (int)m_stoptime.tv_usec;
    m_stop = true;
}

/** \brief Get time from last call to this timer in usec.

**/
long Timer::TimeFromLast_usec() {
    //Calc();
    if(!m_stop)
        Stop();
    return ( m_stop_usec - m_start_usec);
    //return m_timefromlast_usec;
}

/** \brief Get time from last call to this timer in sec.

**/
float Timer::TimeFromLast_sec(){
    //Calc();
    if(!m_stop)
        Stop();
    return ( (m_stop_usec - m_start_usec)/(float)1000000);
    //return m_timefromlast_usec/(float)1000000;
}

/** \brief Get time since this timer was started in usec.

**/
/*long Timer::ElapsedTime_usec() {
    Calc();
    return m_elapsedTime_usec;
}*/

/** \brief Get time since this timer was started in sec.

**/
/*float Timer::ElapsedTime_sec() {
    Calc();
    return m_elapsedTime_usec /(float)1000000;
}*/

void Timer::Calc(){
    //timeval m_endtime;
    //Stop();
  //  m_stop_usec = (m_stoptime.tv_sec * 1000000) + (int)m_stoptime.tv_usec;
    /*long end;
    if(!m_stop){
        gettimeofday(&m_endtime, NULL);
        end = (m_endtime.tv_sec * 1000000) + (int)m_endtime.tv_usec;
       // std::cout << "End: " << end << std::endl;
    }
    m_timefromlast_usec = (end - m_start_usec) - m_elapsedTime_usec;
   // std::cout << "Time: " << m_timefromlast_usec << std::endl;
    m_elapsedTime_usec += m_timefromlast_usec;*/
}
ALICE_END
