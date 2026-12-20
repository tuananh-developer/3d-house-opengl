cmake_minimum_required(VERSION 3.16)
project(AureliaLuxuryVilla VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

add_library(cg_algorithms src/cg_algorithms.cpp)
target_include_directories(cg_algorithms PUBLIC src)

add_executable(luxury-villa
    src/main.cpp
    src/textures.cpp
    src/primitives.cpp
    src/scene_env.cpp
    src/scene_villa.cpp
)

target_include_directories(luxury-villa PRIVATE src)
target_link_libraries(luxury-villa PRIVATE cg_algorithms)

target_link_libraries(luxury-villa PRIVATE
    OpenGL::GL
    OpenGL::GLU
    GLUT::GLUT
)

if(MSVC)
    target_compile_options(luxury-villa PRIVATE /W4)
else()
    target_compile_options(luxury-villa PRIVATE -Wall -Wextra -Wpedantic)
endif()


include(CTest)
if(BUILD_TESTING)
    add_executable(graphics-algorithms-tests tests/graphics_algorithms_tests.cpp)
    target_link_libraries(graphics-algorithms-tests PRIVATE cg_algorithms)
    add_test(NAME graphics-algorithms COMMAND graphics-algorithms-tests)
endif()
