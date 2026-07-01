cmake_minimum_required(VERSION 3.10)
project(Game-Engine LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE INITIALIZER_SOURCES "src/Initializers/*.cpp")
message(STATUS "Sources: ${INITIALIZER_SOURCES}")

add_executable(MainApp 
    main.cpp 
    glad.c 
    ${INITIALIZER_SOURCES}
)
target_compile_definitions(MainApp PRIVATE GLFW_INCLUDE_NONE)

target_include_directories(MainApp PRIVATE include Include)

link_directories(${CMAKE_SOURCE_DIR}/include) 
target_link_directories(MainApp PRIVATE "${CMAKE_SOURCE_DIR}/lib")

target_link_libraries(MainApp PRIVATE 
    glfw3.lib
    opengl32
    gdi32
    user32
)

if(MSVC)
    target_link_options(MainApp PRIVATE "/NODEFAULTLIB:MSVCRT")
endif()