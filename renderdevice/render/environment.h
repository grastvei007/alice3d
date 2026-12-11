/*
 * =====================================================================================
 *
 *       Filename:  environment.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  01/02/2011 01:50:37 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */
#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include <framework/types.h>

ALICE_BEGIN

/** \brief Interface for environments.

    To develop an environment that this engine can render, this
    interface has to be inherited. This is the methods used in the
    render process.

    \warning When these method are implemented make sure that they
            fullfill the description.

**/

class Environment{
    public:
        Environment() = default;
        virtual ~Environment() = default;

        /** \brief Render the environment from the view of the camera.

            @param &camera the view matrix for the camera.

        **/
        virtual void Draw(const Matrix4 &camera) = 0;
};

ALICE_END

#endif

