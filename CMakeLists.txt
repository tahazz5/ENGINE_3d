cmake_minimum_required(VERSION 3.10)
project(ENGINE_3D)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find OpenGL, GLEW, and GLFW
find_package(OpenGL REQUIRED)
find_package(GLEW REQUIRED)
find_package(glfw3 3.3 REQUIRED)

# Add header directories
include_directories(${PROJECT_SOURCE_DIR}/include)
include_directories(${PROJECT_SOURCE_DIR}/extern)

# Source files
set(SOURCE_FILES
    src/main.cpp
    src/engine.cpp
    src/window.cpp
    src/renderer.cpp
    src/shader.cpp
    src/mesh.cpp
    src/camera.cpp
    src/scene.cpp
)

set(HEADER_FILES
    include/engine.h
    include/window.h
    include/renderer.h
    include/shader.h
    include/mesh.h
    include/camera.h
    include/scene.h
    include/math_types.h
)

# Create executable
add_executable(ENGINE_3D ${SOURCE_FILES} ${HEADER_FILES})

# Link libraries
target_link_libraries(ENGINE_3D PUBLIC OpenGL::OpenGL GLEW::GLEW glfw)

# Platform-specific libraries
if(UNIX AND NOT APPLE)
    target_link_libraries(ENGINE_3D PUBLIC X11 pthread)
elseif(APPLE)
    target_link_libraries(ENGINE_3D PUBLIC "-framework CoreFoundation")
endif()
