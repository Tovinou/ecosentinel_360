cmake_minimum_required(VERSION 3.16)

set(__CHECK_GIT_REVISION_DISABLE 1)  # Prevent Git head-ref errors
include($ENV{IDF_PATH}/tools/cmake/project.cmake)

project(ecosentinel_360)
