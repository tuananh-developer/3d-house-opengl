cmake_minimum_required(VERSION 3.16)
project(LuxuryVillaShowcase LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

# Keep all C++ sources under the repository's single top-level src/ directory.
set(VILLA_SOURCE_DIR "${CMAKE_CURRENT_LIST_DIR}/../src/villa_showcase")

add_executable(luxury-villa
    "${VILLA_SOURCE_DIR}/main.cpp"
    "${VILLA_SOURCE_DIR}/textures.cpp"
    "${VILLA_SOURCE_DIR}/primitives.cpp"
    "${VILLA_SOURCE_DIR}/scene_env.cpp"
    "${VILLA_SOURCE_DIR}/scene_villa.cpp"
)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(luxury-villa PRIVATE -Wall -Wextra -Wpedantic)
endif()

target_link_libraries(luxury-villa PRIVATE OpenGL::GL OpenGL::GLU GLUT::GLUT)
