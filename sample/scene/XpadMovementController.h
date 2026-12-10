/*
 * =====================================================================================
 *
 *       Filename:  XpadMovementController.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  08/06/2009 08:28:44 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#ifndef XPAD_MOVEMENTCONTROLLER_H
#define XPAD_MOVEMENTCONTROLLER_H

#include <framework/types.h>
#include <framework/movementcontroller.h>



class XpadMovementController{
    public:
        XpadMovementController(const char *device);
        ~XpadMovementController();

        void Update(float elapsed_time);

    private:
        float m_yawScale;
        float m_rollScale;
        float m_pitchScale;
        float m_velocityScale;

};

#endif
