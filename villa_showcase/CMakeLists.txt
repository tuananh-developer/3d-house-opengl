cmake_minimum_required(VERSION 3.16)
project(LuxuryVillaShowcase LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

add_executable(luxury-villa
    src/main.cpp
    src/textures.cpp
    src/primitives.cpp
    src/scene_env.cpp
    src/scene_villa.cpp
    src/stark_environment.cpp
    src/stark_residence.cpp
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(luxury-villa PRIVATE -Wall -Wextra -Wpedantic)
endif()

target_link_libraries(luxury-villa PRIVATE OpenGL::GL OpenGL::GLU GLUT::GLUT)
