/*
 * =====================================================================================
 *
 *       Filename:  image.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/21/2009 11:12:33 AM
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

#include <framework/types.h>
#include <iostream>

ALICE_BEGIN

class Image{
  public:
        virtual const char* GetData() const = 0;
        virtual int GetWidth() const = 0;
        virtual  int GetHeight() const = 0;
        virtual const char* GetFilename() const = 0;

        friend std::ostream& operator<<(std::ostream &out, const Image &img){
            out << img.GetFilename() << std::endl
            << " Width=" << img.GetWidth() << std::endl
            << " Height=" << img.GetHeight() << std::endl;
            return out;
        }
};

/*std::ostream& operator<<(std::ostream &out, const Image &img){

        return out;
}*/


ALICE_END

#endif

