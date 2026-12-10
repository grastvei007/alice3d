/*
 * =====================================================================================
 *
 *       Filename:  image.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  07/23/2010 08:45:58 PM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */


#ifndef IMAGE_H
#define IMAGE_H

#include <alice/types.h>

ALICE_BEGIN

class Image{
    public:
};

class BMP{
    public:

};

class ALC{
    public:
        ALC();
        ALC(const char *filename);
        ~ALC();

        int ReadFile(const char *filename);
        int WriteFile();
        int WriteFile(const char *filename);

    private:

};

ALICE_END

#endif
