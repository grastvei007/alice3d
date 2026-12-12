#include "heightmap.h"
#define STB_IMAGE_IMPLEMENTATION
#include <3rdparty/stb_image.h>



ALICE_BEGIN

HeightMap::HeightMap(const std::string &filename)
{
    std::string path = getenv("ALICE_DATADIR");
    path.append(filename);

    int width, height, nChannels;
    unsigned char *data = stbi_load(path.c_str(), &width, &height, &nChannels, 0);

    for(unsigned int i = 0; i < height; ++i)
    {
        for(unsigned int j = 0; j < width; ++j)
        {
            unsigned char* pixel = data + (j + width * i) * nChannels;
            unsigned char z = pixel[0];

            alice::Vec3 coord = {(float)i * 10, (float)j * 10, (float)z * 10};
            vertexArray_.push_back(coord);
        }
    }
    stbi_image_free(data);

    // index generation for triangle stips.
    for(unsigned int i = 0; i < height - 1; ++i)
    {
        for(unsigned int j = 0; j < width; ++j)
        {
            for(unsigned int k = 0; k < 2; ++k)
            {
                indices_.push_back(j + width * (i + k));
            }
        }
    }
    numberTriangleStrips_ = height - 1;
    numberVerticesPerTriangleStrip_ = width * 2;

}

HeightMap::HeightMap(const HeightMap &heightMap) :
    vertexArray_(heightMap.vertexArray_),
    indices_(heightMap.indices_),
    numberTriangleStrips_(heightMap.numberTriangleStrips_),
    numberVerticesPerTriangleStrip_(heightMap.numberVerticesPerTriangleStrip_)
{

}


ALICE_END