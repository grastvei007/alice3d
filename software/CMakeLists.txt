cmake_minimum_required(VERSION 3.16)
project(software LANGUAGES C CXX)

set (CMAKE_CXX_STANDARD 20)

find_package(Qt6 REQUIRED COMPONENTS Widgets Gui OpenGLWidgets Core)
set(CMAKE_AUTOMOC "YES")
set(CMAKE_AUTOUIC "YES")

add_executable(software
	main.cpp
	app/app.h app/app.cpp
	ui/mainwindow.h ui/mainwindow.cpp
	ui/renderwidget.h ui/renderwidget.cpp
	app/player.h app/player.cpp
)


target_link_libraries(software PRIVATE Qt6::Widgets Qt6::Gui Qt6::OpenGLWidgets Qt6::Core)
target_link_libraries(software PRIVATE X11)

target_link_libraries(software PRIVATE renderdevice)
target_link_libraries(software PRIVATE math)
target_link_libraries(software PRIVATE framework)
target_link_libraries(software PRIVATE io)