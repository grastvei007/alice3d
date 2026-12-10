cmake_minimum_required(VERSION 3.16)
project(wonderland)

set (CMAKE_CXX_STANDARD 20)

add_executable(wonderland
    main.cpp

    headers/bullet.h
    headers/level.h
    headers/main.h
    headers/player.h

    bullet.cpp
    object.cpp
    player.cpp
    level.cpp

)

#if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    message("Debug mode")
    target_link_libraries(wonderland PRIVATE renderdevice)
    target_link_libraries(wonderland PRIVATE math)
    target_link_libraries(wonderland PRIVATE framework)
    target_link_libraries(wonderland PRIVATE io)

#else()
#    message("Release mode")

#endif()
