cmake_minimum_required(VERSION 3.16)
project(ThreeDHouseOpenGL VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

# Team 3D house application.
add_executable(3d-house-opengl
    src/main.cpp
    src/camera.cpp
    src/environment.cpp
    src/house.cpp
    src/render_utils.cpp
)

target_include_directories(3d-house-opengl PRIVATE include)

target_link_libraries(3d-house-opengl PRIVATE
    OpenGL::GL
    OpenGL::GLU
    GLUT::GLUT
)

# AURELIA luxury-villa showcase. Kept as a separate executable target,
# while sharing the repository's top-level CMake configuration and dependencies.
add_executable(luxury-villa
    src/villa_showcase/main.cpp
    src/villa_showcase/textures.cpp
    src/villa_showcase/primitives.cpp
    src/villa_showcase/scene_env.cpp
    src/villa_showcase/scene_villa.cpp
)

target_include_directories(luxury-villa PRIVATE src/villa_showcase)

target_link_libraries(luxury-villa PRIVATE
    OpenGL::GL
    OpenGL::GLU
    GLUT::GLUT
)

if(MSVC)
    target_compile_options(3d-house-opengl PRIVATE /W4)
    target_compile_options(luxury-villa PRIVATE /W4)
else()
    target_compile_options(3d-house-opengl PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(luxury-villa PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(BUILD_TESTING)
    add_executable(camera-tests
        tests/camera_test.cpp
        src/camera.cpp
    )

    target_include_directories(camera-tests PRIVATE include)
    target_link_libraries(camera-tests PRIVATE OpenGL::GLU)

    if(MSVC)
        target_compile_options(camera-tests PRIVATE /W4)
    else()
        target_compile_options(camera-tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()

    add_test(NAME camera-behavior COMMAND camera-tests)
endif()
