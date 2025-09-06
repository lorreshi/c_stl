cmake_minimum_required(VERSION 3.29)
project(c_stl C)

set(CMAKE_C_STANDARD 17)

add_executable(c_stl main.c
        src/c_vector.h
        src/c_vector.c)
