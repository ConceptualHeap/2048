cmake_minimum_required(VERSION 3.16.0)

# Set C++ standard before project
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Project declaration should be early
project(2048)

# Find packages
find_package(SDL3 REQUIRED)
find_package(SDL3_image REQUIRED)

# Collect source files
file(GLOB HEADERS "src/*.h")
file(GLOB SOURCES "src/*.cpp")

# Create executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Link libraries (can combine into one call)
target_link_libraries(${PROJECT_NAME} PRIVATE 
    SDL3::SDL3
    SDL3_image::SDL3_image
)

# Optional: Add some debug info
message(STATUS "Found SDL3: ${SDL3_FOUND}")
message(STATUS "Found SDL3_image: ${SDL3_image_FOUND}")
message(STATUS "C++ Compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "C++ Compiler ID: ${CMAKE_CXX_COMPILER_ID}")
