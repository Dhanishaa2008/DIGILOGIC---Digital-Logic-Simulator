cmake_minimum_required(VERSION 3.16)
project(DIGI_LOGIC VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(DIGI-LOGIC
    src/main.cpp
    src/mainwindow.h
    src/mainwindow.cpp
    src/logicgate.h
    src/logicgate.cpp
)

target_link_libraries(DIGI-LOGIC PRIVATE Qt6::Widgets)
