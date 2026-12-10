/*
 * =====================================================================================
 *
 *       Filename:  Device_info.cpp
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  07/25/2009 11:48:45 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#include <alice/renderdevice/Device.h>

ALICE_BEGIN

/** \print information about the renderdevice.

**/
void Device::PrintInfo() const{
    std::cout << "Vendor: " << m_vendor << std::endl
        << "Renderer: " << m_renderer << std::endl
        << "Version: " << m_version << std::endl;

}

/** \brief Test if an extension is available for the system.

**/
bool Device::IsExtensionSupported(const char *extension){
    std::vector<std::string>::iterator iter;// = m_extensions.begin();
    for(iter= m_extensions.begin(); iter != m_extensions.end(); iter++){
        if( *iter == extension){
            return true;
        }
    }

    return false;
}

/** \brief Tell what type of perspective that are in use.

**/
int Device::GetPerspective() const{
    return m_perspective;
}

/** \brief Get the width of the render device.

**/
int Device::Width() const{
    return m_width;
}

/** \brief Get the height of the render device.
**/
int Device::Height() const{
    return m_height;
}
ALICE_END

