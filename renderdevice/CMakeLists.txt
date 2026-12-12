cmake_minimum_required(VERSION 3.16)
project(renderdevice)

set (CMAKE_CXX_STANDARD 20)


add_library(renderdevice SHARED
    RenderDevice.hpp
    Device.h
    RenderModel.hpp
    Skin.hpp
    models.h
    config.h
    fileheaders.h

    cg/Shadder.h

    image/bmp.h
    image/image.h
    image/jpeg.h
    image/jpg.h
    image/tga.h

    model/billboard.h
    model/model.h
    model/rectangle.h

    render/environment.h
    render/font.h
    render/glFont.h
    render/glString.h
    render/light.h
    render/renderBsp.h
    render/renderCube.h
    render/renderMD2.h
    render/renderPolygon.h
    render/shadowvolume.h
    render/vertex.h

    Device.cpp
    Device_debug.cpp
    Device_extensions.cpp
    Device_info.cpp
    Device_init.cpp
    Device_init2D.cpp
    Device_render.cpp
    Device_render2D.cpp
    Device_render3D.cpp
    Device_shadow.cpp
    FontEngine.cpp
    glFont.cpp
    Light.cpp
    ModelManager.cpp
    ModelManager_files.cpp
    RenderDevice.cpp
    RenderModel.hpp
    SkinManager.cpp

    cg/Shadder.cpp
    cg/Shadder_bindings.cpp
    cg/Shadder_init.cpp
    cg/Shadder_manager.cpp

    environment/renderBsp.cpp

    image/bmp.cpp
    image/jpeg.cpp
    image/jpg.cpp
    image/tga.cpp

    model/billboard.cpp
    model/glString.cpp
    model/Material.cpp
    model/rectangle.cpp
    model/renderCube.cpp
    model/renderMD2.cpp
    model/RenderMesh.cpp
    model/RenderModel.cpp
    model/renderPolygon.cpp
    model/shadowvolume.cpp
    model/Skin.cpp
    modelmanager.h
    environment/renderheightmap.h environment/renderheightmap.cpp
)

target_link_libraries(renderdevice PRIVATE SDL GL GLU glut jpeg pthread)
target_link_libraries(renderdevice PRIVATE framework)