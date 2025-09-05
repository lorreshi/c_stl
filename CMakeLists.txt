cmake_minimum_required(VERSION 3.29)
project(c_stl C)

set(CMAKE_C_STANDARD 17)

add_executable(c_stl main.c
        c_vector.h
        c_vector.c)
