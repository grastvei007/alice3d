cmake_minimum_required(VERSION 3.16)
project(math)

set (CMAKE_CXX_STANDARD 20)



add_library(math SHARED
    include/aabb.h
    include/bb_sphere.h
    include/cbb.h
    include/matrix2.h
    include/matrix4.h
    include/obb.h
    include/plane.h
    include/point.h
    include/polygon.h
    include/quaternion.h
    include/ray.h
    include/rbb.h
    include/vector.h

    aabb.cpp
    bb_sphere.cpp
    cbb.cpp
    matrix2.cpp
    matrix4.cpp
    obb.cpp
    plane.cpp
    point.cpp
    polygon.cpp
    quaternion.cpp
    ray.cpp
    rbb.cpp
    vector2.cpp
    vector3.cpp
)
