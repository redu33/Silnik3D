cmake_minimum_required(VERSION 4.0)
project(Silnik3D)

set(CMAKE_CXX_STANDARD 20)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

add_subdirectory(external/glfw)

find_package(OpenGL REQUIRED)

add_executable(Silnik3D src/main.cpp
        src/Engine.cpp
        src/Engine.h
        src/PrimitiveRenderer.cpp
        src/PrimitiveRenderer.h
        src/Cube.cpp
        src/Cube.h)

target_include_directories(Silnik3D PRIVATE external/glm)

target_link_libraries(Silnik3D PRIVATE
        glfw
        OpenGL::GL
)