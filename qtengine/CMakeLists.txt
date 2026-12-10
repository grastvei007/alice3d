cmake_minimum_required(VERSION 3.16)
project(qtengine LANGUAGES C CXX)

set (CMAKE_CXX_STANDARD 20)

find_package(Qt6 REQUIRED COMPONENTS Widgets Gui OpenGLWidgets)
set(CMAKE_AUTOMOC ON)

add_executable(qtengine
    main.cpp
    engine.h
    player.h
    bullet.h

    engine.cpp
    player.cpp
    bullet.cpp
    scene.h scene.cpp
)


target_link_libraries(qtengine PRIVATE Qt6::Widgets Qt6::Gui Qt6::OpenGLWidgets)

target_link_libraries(qtengine PRIVATE renderdevice)
target_link_libraries(qtengine PRIVATE math)
target_link_libraries(qtengine PRIVATE framework)
target_link_libraries(qtengine PRIVATE io)