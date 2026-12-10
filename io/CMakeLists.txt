cmake_minimum_required(VERSION 3.16)
project(io)

set (CMAKE_CXX_STANDARD 20)


add_library(io SHARED
    GamePad.h
    Keyboard.h
    Keys.h

    GamePad.cpp
    Keyboard.cpp
)