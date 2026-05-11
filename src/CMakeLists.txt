cmake_minimum_required(VERSION 4.2)
project(Alterdune)

set(CMAKE_CXX_STANDARD 14)

include_directories(src)

add_executable(Alterdune
        act.h
        combat.cpp
        combat.h
        entity.cpp
        entity.h
        item.cpp
        item.h
        main.cpp
        load.cpp
        load.h
        frame.cpp
        frame.h
)
