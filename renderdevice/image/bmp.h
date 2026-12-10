/*
 * =====================================================================================
 *
 *       Filename:  bmp.h
 *
 *    Description:
 *
 *        Version:  1.0
 *        Created:  06/21/2009 11:12:43 AM
 *       Revision:  none
 *       Compiler:  gcc
 *
 *         Author:  first_name last_name (fl), fl@my-company.com
 *        Company:  my-company
 *
 * =====================================================================================
 */

#ifndef BMP_H
#define BMP_H

#include <framework/types.h>
#include <renderdevice/image/image.h>

ALICE_BEGIN

struct BMPFILEHEADER{
    char magic[2];
    int size;
    short reserved0;
    short reserved1;
    int offsetData;

}PACK_STRUCT;

struct BITMAPINFOHEADER{
    int     biSize;
    int     biWidth;
    int     biHeight;
    short   biPlanes;
    short   biBitCount;
    int     biCompression;
    int     biSizeImage;
    int     biXPelsPerMeter;
    int     biYPelsPerMeter;
    int     biClrUsed;
    int     biClrImportant;
}PACK_STRUCT;


class BMP : public Image{
public:
    BMP();
    BMP(const char* filename);
    virtual ~BMP();


    // virtual functions
    const char* GetData() const;
    int GetWidth() const;
    int GetHeight() const;
    const char* GetFilename() const;

protected:
    char * m_cpFilename;
    char * m_cpData;
    int m_width;
    int m_height;
};

ALICE_END

#endif

