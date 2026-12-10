cmake_minimum_required(VERSION 3.16)
project(sample)

set (CMAKE_CXX_STANDARD 20)

add_executable(sample
    main.cpp

    scene/Object.h
    scene/XpadMovementController.h

    scene/Object.cpp
    scene/XpadMovementController.cpp
)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    message("Debug mode")
    target_link_libraries(sample PRIVATE renderdevice)
    target_link_libraries(sample PRIVATE math)
    target_link_libraries(sample PRIVATE framework)
    target_link_libraries(sample PRIVATE io)

else()
    message("Release mode")

endif()
