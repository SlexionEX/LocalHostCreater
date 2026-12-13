cmake_minimum_required(VERSION 3.21)

project(LocalHostCreater
    VERSION 1.0.0
    DESCRIPTION "Local static server launcher (Qt 6 Widgets)"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

qt_standard_project_setup()

add_executable(LocalHostCreater WIN32
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)

target_link_libraries(LocalHostCreater PRIVATE Qt6::Widgets Qt6::Network)

if(MSVC)
    target_compile_options(LocalHostCreater PRIVATE /utf-8 /W3)
endif()
