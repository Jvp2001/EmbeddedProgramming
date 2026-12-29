cmake_minimum_required(VERSION 4.4 FATAL_ERROR)

set(EMBEDDED_CPU_FLAGS -mcpu=cortex-m7 -mthumb -mfpu=fpv5-d16 -mfloat-abi=hard)

set(EMBEDDED_CORTEX "CortexM7")
set(EMBEDDED_STM32 "STM32H753")
ADD_EMBEDDED_APPLICATION(TestApplication)
