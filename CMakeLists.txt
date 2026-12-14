cmake_minimum_required(VERSION 4.4)
project(untitled)

set(CMAKE_CXX_STANDARD 26)

add_executable(untitled main.cpp
        City.h
        Organism.h
        Organism.cpp
        City.cpp
        Human.cpp
        Human.h
        Zombie.cpp
        Zombie.h)
