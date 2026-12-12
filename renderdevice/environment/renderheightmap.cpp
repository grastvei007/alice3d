#include "renderheightmap.h"
#include <vector>


ALICE_BEGIN

RenderHeightMap::RenderHeightMap(const HeightMap &heightMap) : HeightMap(heightMap)
{
    glGenVertexArrays(1, &terrainVAO_);
    glBindVertexArray(terrainVAO_);

    glGenBuffers(1, &terrainVBO_);
    glBindBuffer(GL_ARRAY_BUFFER, terrainVBO_);
    glBufferData(GL_ARRAY_BUFFER, vertexArray_.size() * sizeof(float) * 3, vertexArray_.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
    glEnableVertexAttribArray(0);

    glGenBuffers(1, &terrainEBO_);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, terrainEBO_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 indices_.size() * sizeof(unsigned int), // size of indices buffer
                 indices_.data(),                           // pointer to first element
                 GL_STATIC_DRAW);
}

void RenderHeightMap::Draw(const Matrix4 &view)
{
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glBindVertexArray(terrainVAO_);
    for(unsigned int i = 0; i< numberTriangleStrips_; ++i)
    {
        glDrawElements(GL_TRIANGLE_STRIP, numberVerticesPerTriangleStrip_, GL_UNSIGNED_INT,
                       (void*)(sizeof(unsigned int) * numberVerticesPerTriangleStrip_ * i));
    }
}


ALICE_END