cmake_minimum_required(VERSION 3.5)

# Set project version
set(PROJECT_VER "1.0.0")

# Include ESP-IDF project configuration
include($ENV{IDF_PATH}/tools/cmake/project.cmake)

# Set project name and version
project(ecosentinel_360 VERSION ${PROJECT_VER}) 