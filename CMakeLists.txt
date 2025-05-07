cmake_minimum_required(VERSION 3.31)
project(billboardBaseball)

set(CMAKE_CXX_STANDARD 23)

find_package(raylib REQUIRED)

add_executable(billboardBaseball main.cpp
        Baseball.cpp
        Baseball.hpp
        BaseballPlayer.cpp
        BaseballPlayer.hpp)

target_link_libraries(billboardBaseball raylib)
