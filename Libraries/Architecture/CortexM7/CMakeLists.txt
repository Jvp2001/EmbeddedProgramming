cmake_minimum_required(VERSION 4.4 FATAL_ERROR)

set(EMBEDDED_CPU_FLAGS -mcpu=cortex-m7 -mthumb -mfpu=fpv5-d16 -mfloat-abi=hard)
ADD_EMBEDDED_LIBRARY(CortexM7)
