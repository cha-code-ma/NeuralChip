cmake_minimum_required(VERSION 3.16)
project(simulation LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_WAYLAND OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
add_subdirectory(../glfw-3.5.1 glfw-build)

find_package(OpenGL REQUIRED)

add_executable(simulation
    main.cpp
    glad.c
)

target_include_directories(simulation PRIVATE ../include)

target_link_libraries(simulation PRIVATE glfw OpenGL::GL)