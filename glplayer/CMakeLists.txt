cmake_minimum_required(VERSION 3.16)
project(glplayer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(glfw3 REQUIRED)
add_executable(glplayer src/main.cpp)

target_link_libraries(glplayer PRIVATE glfw "-framework OpenGL")

if(APPLE)
    target_compile_definitions(glplayer PRIVATE GL_SILENCE_DEPRECATION)
endif()