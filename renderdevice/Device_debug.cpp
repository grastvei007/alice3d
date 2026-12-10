/*
 * =====================================================================================
 *
 *       Filename:  Device_debug.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  02/06/2011 08:59:20 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#include <renderdevice/Device.h>

ALICE_BEGIN

#if DEBUG

void Device::DrawRay(const Ray &ray) const{

}

void Device::DrawRay(const Ray &ray, float L) const{
    Vector3 pos = ray.GetOrigon();
    Vector3 end = (ray.GetDirection() * L) + pos;
    glTranslatef(pos[0], pos[1], pos[2] );
    glColor3f(0.0, 0.0, 1.0);
    glBegin( GL_LINE );
        glVertex3fv(pos.toArray() );
        glVertex3fv(end.toArray() );
    glEnd();
    glPopMatrix();
    glColor3f(1.0, 1.0, 1.0);
}

#endif

ALICE_END
