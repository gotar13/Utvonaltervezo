cmake_minimum_required(VERSION 4.0)
project(forraskodok C)

set(CMAKE_C_STANDARD 99)

add_executable(main
        main.c
        cim.c
        file_beolv.c
        file_beolv.h
        graf.c
        graf.h
        menu.c
        menu.h
        debugmalloc.h
        cim.h)

target_compile_options(main PRIVATE -Wall -Werror -pedantic)
