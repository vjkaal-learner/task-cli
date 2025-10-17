cmake_minimum_required(VERSION 3.10)
project(TaskManager C)

set(CMAKE_C_STANDARD 99)

# Enable testing
enable_testing()

# Include headers
include_directories(${CMAKE_SOURCE_DIR}/inc)

# Add subdirs
add_subdirectory(src)
add_subdirectory(Testing)
