cmake_minimum_required(VERSION 3.22)

project(workshop_linux C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_compile_options(-g -O0)

add_executable(workshop_linux
    platform.c
    main.c
    ../common/src/app.c
    ../common/src/worker.c
    ../common/src/command_parser.c
    ../common/src/sequence.c
)

target_include_directories(workshop_linux PRIVATE
    ../common/include
)
