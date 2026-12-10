#include "tga.h"
#include <memory.h>
#include <fstream>


ALICE_BEGIN

TGA::TGA() : m_width(0), m_height(0){
    m_filename = NULL;
    m_data = NULL;
}

TGA::TGA(const std::string &filename)
{
    m_filename = new char[filename.size()];
    memcpy( m_filename, filename.c_str(), filename.size() );
    std::ifstream file;
    try{
		file.open(filename.c_str(), std::ios::in | std::ios::binary );
		if(!file){
		    //std::cout << "Error opening file: " << filename << std::endl;
			throw;
		}
		TGAheader header;
        file.read( (char*)&header.h, sizeof(TGAheader) );

        // data to determine if a TGA file is compresed or
        // uncompresed.
        char uTGAcompare[12] = {0,0,2,0,0,0,0,0,0,0,0,0}; // uncompressed
        char cTGAcompare[12] = {0,0,10,0,0,0,0,0,0,0,0,0}; // compressed
        if(memcmp(uTGAcompare, &header.h, sizeof(TGAheader)) == 0){
            LoadUncompressedTGA(file);
        }else if(memcmp(cTGAcompare, &header.h, sizeof(TGAheader)) == 0){
            LoadCompressedTGA(file);
        }
        file.close();
    }catch(const char *msg){
        if(file) file.close();
        std::cout << "Error opening file: " << filename << std::endl;
    }


}

TGA::~TGA(){
    if( m_data ) delete [] m_data;
    m_data = NULL;
}

const char* TGA::GetData() const{
    return m_data;
}


int TGA::GetWidth() const{
    return m_width;
}


int TGA::GetHeight() const{
    return m_height;
}


const char* TGA::GetFilename() const{
    return m_filename;
}

void TGA::LoadUncompressedTGA(std::ifstream &file ){


	TGA_ header;
	file.read( (char*)&header.header, 6);

	img.width = (int)header.header[1] * 256 + (int)header.header[0];
	img.heigth = (int)header.header[3] *256 + (int)header.header[2];
	img.bpp = (int)header.header[4];


	// check for some errors.
	if( (img.width <= 0) || (img.heigth <= 0) ){
		std::cerr << "Image has no size" << std::endl;
//		return img;
	}
	if( (img.bpp != 24) || (img.bpp != 32) ){
		std::cerr << "bpp error" << std::endl;
//		return img;
	}

	if(img.bpp == 24){
		img.type = 1;
	}else{
		img.type = 2;
	}

	int size = img.width * img.heigth * (img.bpp/8);
	img.data = new char[ size  ];
	file.read(img.data, size);

	// swap from BGR to RGB.
	for(int i=0; i<size; i+=(img.bpp/8) ){
		img.data[i] ^= img.data[i +2] ^=
		img.data[i] ^= img.data[i + 2];
	}
    m_width = img.width;
    m_height = img.heigth;
    m_data = new char[size];
    memcpy(m_data, img.data, size);
    delete img.data;
	//return img;
}

void TGA::LoadCompressedTGA( std::ifstream &file ) {
	TGAimage img;

	TGA_ header;
	file.read( (char*)&header.header, 6);

	img.width = (int)header.header[1] * 256 + (int)header.header[0];
	img.heigth = (int)header.header[3] *256 + (int)header.header[2];
	img.bpp = (int)header.header[4];

	// check for some errors.
	if( (img.width <= 0) || (img.heigth <= 0) ){
		std::cerr << "Image has no size" << std::endl;
//		return img;
	}
	if( (img.bpp != 24) || (img.bpp != 32) ){
		std::cerr << "bpp error" << std::endl;
//		return img;
	}

	if(img.bpp == 24){
		img.type = 1;
	}else{
		img.type = 2;
	}

	/*int size = img.width * img.heigth * (img.bpp/8);
	img.data = new char[ size  ];

	int numberOfPixels = img.width * img.heigth;
	int currentPixel = 0;
	int currentByte = 0;
	int pixelBuffer[ img.bpp/8 ];*/

/*
	do{
		char chunkheader = 0;
		file.read(&chunkheader, 1);

		if(chunkheader <128){
			chunkheader++;

		}

	}
*/
	std::cerr << "Compressed TGA file is not implemented jet" << std::endl;
	//return img;
}

ALICE_END
