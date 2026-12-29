cmake_minimum_required(VERSION 4.4 FATAL_ERROR)


ADD_EMBEDDED_LIBRARY(STM32H753 LIBS "CortexM7")

message("Include path: " ${CMAKE_INCLUDE_PATH})