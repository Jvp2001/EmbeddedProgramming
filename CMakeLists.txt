cmake_minimum_required(VERSION 4.4 FATAL_ERROR)

add_subdirectory(Libraries)

# Host builds: make sure ESTD (and its Testing folder) is part of the build.
if (NOT CMAKE_CROSSCOMPILING AND NOT TARGET ESTD)
    add_subdirectory(Libraries/ESTD)
endif ()