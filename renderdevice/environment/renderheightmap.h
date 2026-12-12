#ifndef RENDERHEIGHTMAP_H
#define RENDERHEIGHTMAP_H

#include <framework/types.h>
#include <framework/heightmap.h>
#include <renderdevice/render/environment.h>
#define GL_GLEXT_PROTOTYPES
#include <GL/gl.h>
#include <GL/glext.h>

ALICE_BEGIN

class RenderHeightMap : public HeightMap, public Environment
{
public:
    RenderHeightMap(const HeightMap &heightMap);

    void Draw(const Matrix4 &view) override;

private:
    GLuint terrainVAO_;
    GLuint terrainVBO_;
    GLuint terrainEBO_;
};

ALICE_END

#endif // RENDERHEIGHTMAP_H
