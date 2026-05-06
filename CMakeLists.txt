cmake_minimum_required(VERSION 3.20)
project(SDLExamTemplate LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(SDLExam
        src/main.cpp
        src/game.cpp
        src/entity.cpp
        src/component.cpp
        src/transform_component.cpp
        src/transform_component.h
        src/rectangle_render_component.h
        src/rectangle_render_component.cpp
        src/cell_component.h
        src/cell_component.cpp
)

find_package(SDL3 REQUIRED CONFIG)
target_link_libraries(SDLExam PRIVATE SDL3::SDL3)