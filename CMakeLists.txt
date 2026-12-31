cmake_minimum_required(VERSION 4.4 FATAL_ERROR)

include(ProjectHelpers.cmake)
add_subdirectory(Libraries)
add_subdirectory(Applications)
set(CMAKE_C_FLAGS_DEBUG "-O0 -g3")
set(CMAKE_CXX_FLAGS_DEBUG "-O0 -g3")

if (CMAKE_CROSSCOMPILING)
    add_compile_options(-mcpu=cortex-m7 -mthumb -mfpu=fpv5-d16 -mfloat-abi=hard)
    add_link_options(-mcpu=cortex-m7 -mthumb -mfpu=fpv5-d16 -mfloat-abi=hard)
endif ()