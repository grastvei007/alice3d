cmake_minimum_required(VERSION 3.16)
project(math)

set (CMAKE_CXX_STANDARD 20)

include_directories(${CMAKE_CURRENT_SOURCE_DIR})
include_directories(${Data})

add_subdirectory(math)
add_subdirectory(renderdevice)
add_subdirectory(framework)
add_subdirectory(io)
add_subdirectory(sample)
add_subdirectory(games)
add_subdirectory(qtengine)
add_subdirectory(software)