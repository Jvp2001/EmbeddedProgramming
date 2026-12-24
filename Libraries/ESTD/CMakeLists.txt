cmake_minimum_required(VERSION 4.4 FATAL_ERROR)


include(../LibraryHelpers.cmake)

ADD_EMBEDDED_LIBRARY(ESTD "" "" "")

set_source_files_properties(./Public/ESTD/Algorithms.ixx PROPERTIES
        COMPILE_OPTIONS "-fno-tree-loop-distribute-patterns"
)

if(NOT ${CMAKE_SYSTEM_NAME} STREQUAL "Generic")
    message("Native compilation!")
    target_compile_definitions(ESTD PRIVATE ESTD_TESTING)
endif ()