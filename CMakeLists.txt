target_include_directories(your_target_name PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/src/include
)

add_executable(YourExecutableName src/Initializers/Window.cpp)
# add_executable(YourExecutableName src/Initializers/Object.cpp)