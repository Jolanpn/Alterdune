cmake_minimum_required(VERSION 4.2)
project(Alterdune)

set(CMAKE_CXX_STANDARD 14)

include_directories(src)

add_executable(Alterdune
        src/act.hpp
        src/combat.cpp
        src/combat.hpp
        src/entity.cpp
        src/entity.hpp
        src/item.cpp
        src/item.hpp
        src/main.cpp
        src/map.cpp
        src/load.cpp
        src/load.h
)
