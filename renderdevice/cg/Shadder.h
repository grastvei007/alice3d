/*
 * =====================================================================================
 *
 *       Filename:  Shadder.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/28/2009 11:37:01 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef SHADDER_H
#define SHADDER_H

#include <GL/gl.h>
#include <GL/glu.h>
//#include <Cg/cg.h>
//#include <Cg/cgGL.h>
#include <framework/types.h>
#include <renderdevice/RenderDevice.hpp>

//static CGcontext m_CgContext;

ALICE_BEGIN


class Shadder : public ShadderManager{
    public:
        Shadder();
        ~Shadder();


        void LoadFile(const char *filname);
        bool isReady() const;
    protected:
        bool m_ok;
        /*CGcontext m_CgContext;
        CGprofile m_CgVertexProfile;
        CGprofile m_CgFragmentProfile;*/
       // CGcontext m_CgContext;
       /* std::map<std::string, CGprogram> m_CgPrograms; disabled for now */
       // CGprogram& CgProgram;
};

ALICE_END

#endif


