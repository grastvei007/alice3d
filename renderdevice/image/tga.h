#ifndef TGA_H
#define TGA_H

#include <framework/types.h>
#include "image.h"

#include <fstream>
#include <iostream>

ALICE_BEGIN





// Load a TGA file from file.
//TGAimage LoadTGA(const char* filename);



class TGA : public Image{
    public:
        TGA();
        TGA( const std::string &filename);
        ~TGA();

        //
        const char* GetData() const;
        int GetWidth() const;
        int GetHeight() const;
        const char* GetFilename() const;

    protected:
        int m_width;
        int m_height;
        char *m_data;
        char *m_filename;

    private:

        struct TGAheader{
            char h[12]; // to determine filetype
        };

        struct TGA_{
            char header[6];
            unsigned int bytesPerPixel;
            unsigned int imageSize;
            unsigned int type;
            unsigned int height;
            unsigned int width;
            unsigned int bpp;
        };

        struct TGAimage{
            int type; // 1 RGB, 2 RGBA
            int width;
            int heigth;
            int bpp;
            char *data;
        };

        TGAimage img;

            // helper functions to load TGA files.
        void LoadUncompressedTGA(std::ifstream &file );
        void LoadCompressedTGA( std::ifstream &file );

};

ALICE_END

#endif

