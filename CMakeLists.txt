cmake_minimum_required(VERSION 3.20)

project(burning_ship)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB_RECURSE srcs CMAKE_CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_executable(burning_ship 
    main.cpp
    ${srcs}
)

target_include_directories(burning_ship PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src/")

# glfw
add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/external/glfw-3.5.1/glfw-3.5.1")
target_link_libraries(burning_ship PRIVATE glfw)

# glad
add_library(glad STATIC "${CMAKE_CURRENT_SOURCE_DIR}/external/glad/src/glad.c")
target_include_directories(glad PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/external/glad/include")
target_link_libraries(burning_ship PRIVATE glad)

# shader copy
add_custom_target(copy_shaders ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/shader"
        "${CMAKE_CURRENT_BINARY_DIR}/shader"
)

add_dependencies(burning_ship copy_shaders)