cmake_minimum_required(VERSION 4.4 FATAL_ERROR)
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

add_subdirectory(ESTD)
add_subdirectory(Hardware)
if (NOT ${CMAKE_CROSSCOMPILING})
    add_subdirectory(ESTD/Testing)
endif ()