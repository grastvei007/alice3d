/*
 * =====================================================================================
 *
 *       Filename:  Light.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/28/2009 01:56:30 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef LIGHT_H
#define LIGHT_H

#include <framework/types.h>
#include <renderdevice/Skin.hpp>
#include <math/include/vector.h>

ALICE_BEGIN

class Light{
    public:
        Light();
        virtual ~Light();

        void SetPosition(const Vector3 &pos);
        void SetMaterial(const Material &mtl);

        const Vector3& GetPosition() const;
        const Material& GetMaterial() const;

    protected:
        Material m_material;
        Vector3 m_position;

};

ALICE_END

#endif


