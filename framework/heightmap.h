#ifndef HEIGHTMAP_H
#define HEIGHTMAP_H

#include <string>
#include <framework/types.h>

#include <math/include/vector.h>
#include <vector>

ALICE_BEGIN

class HeightMap
{
public:
    HeightMap(const std::string &filename);
    HeightMap(const HeightMap &heightMap);

protected:
    std::vector<alice::Vec3> vertexArray_;
    std::vector<unsigned int> indices_;

    unsigned int numberTriangleStrips_ = 0;
    unsigned int numberVerticesPerTriangleStrip_ = 0;
};


ALICE_END

#endif // HEIGHTMAP_H
