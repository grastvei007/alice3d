cmake_minimum_required(VERSION 3.16)
project(framework)

set (CMAKE_CXX_STANDARD 20)

add_library(framework SHARED
    alc.h
    array.h
    binarystream.h
    Bitfields.h
    bsp.h
    bsp_objects.h
    bspheaders.h
    camera.h
    cube.h
    filename.h
    image.h
    lifetime.h
    linkedlist.h
    MD2.h
    MD2headers.h
    movement.h
    movementcontroller.h
    movementcontroller2D.h
    NewDelete.h
    obj.h
    object.h
    objectNoMotion.h
    tags.h
    timer.h
    thread.h
    types.h
    vertexArray.h

    alc.cpp
    array.cpp
    binarystream.cpp
    Bitfields.cpp
    bmp.cpp
    bsp.cpp
    bsp_objects.cpp
    camera.cpp
    camera_third_person.cpp
    cube.cpp
    filename.cpp
    jpg.cpp
    lifetime.cpp
    linkedlist.cpp
    Material.cpp
    MD2.cpp
    Mesh.cpp
    movement.cpp
    movementcontroller.cpp
    movementcontroller2D.cpp
    newdelete.cpp
    Obj.cpp
    object.cpp
    objectNoMotion.cpp
    thread.cpp
    timer.cpp
    heightmap.h heightmap.cpp

)

target_link_libraries(framework PRIVATE png)
