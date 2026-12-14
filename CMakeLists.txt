cmake_minimum_required(VERSION 4.4)
project(praktikum_4 C)

set(CMAKE_C_STANDARD 11)

add_executable(praktikum_4 main.c
        reader.h
        reader.c
        noten.c
        noten.h
        caesar.c
        caesar.h)
