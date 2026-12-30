cmake_minimum_required(VERSION 3.10.0)
project(CollisionsAndCameraMovement VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} ${CMAKE_CURRENT_SOURCE_DIR}/cmake)


find_package(OpenGL REQUIRED)
find_package(glfw3 REQUIRED)

include(CTest)
enable_testing()

set(PROJECT_SOURCES
    src/main.cpp
    src/glad.c
    src/old_collisions/sphere_collider.cpp
    src/old_collisions/box_collider.cpp
    src/collisions/collider_sphere.cpp
    src/collisions/collider_box.cpp
)

add_executable(CollisionsAndCameraMovement ${PROJECT_SOURCES})

target_include_directories(CollisionsAndCameraMovement PUBLIC 
    Implementation
    include
    include/collisions
    include/old_collisions
    dependencies
    src
    src/old_collisions
    src/collisions
    glm
    bin
    GLFW
    glad
)

set_target_properties(CollisionsAndCameraMovement PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/bin"
)

target_link_libraries(CollisionsAndCameraMovement ${GLFW3_LIBRARY} OpenGL::GL)

if(MSVC)
    target_link_options(CollisionsAndCameraMovement PRIVATE "/NODEFAULTLIB:MSVCRT" "/NODEFAULTLIB:LIBCMT")
endif()