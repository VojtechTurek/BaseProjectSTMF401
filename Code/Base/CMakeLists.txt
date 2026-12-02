# Set the minimum version of CMake that can be used
cmake_minimum_required(VERSION 3.20)

# Enable compile command to ease indexing with e.g. clangd
set(CMAKE_EXPORT_COMPILE_COMMANDS TRUE)
set(CMAKE_C_COMPILER_FORCED TRUE)
set(CMAKE_CXX_COMPILER_FORCED TRUE)

# Set target definition variables required by the toolchain file
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/target.cmake)

# Set the toolchain file for cross-compilation
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/gcc-arm-none-eabi.cmake)

# Project definition
project(Base)

# Enable CMake support for ASM and C/CPP languages
enable_language(C CXX ASM)

set(PROJECT_NAME Base)

# Path to the STM32F4xx LL library (CMSIS + LL drivers) at the repository root
set(LL_LIBRARY_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../../LL_LIBRARY")

# Create an executable object type
add_executable(${PROJECT_NAME})

# Include additional CMake files for flags, components, and files
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/flags.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/components.cmake)
include(${CMAKE_CURRENT_SOURCE_DIR}/cmake/files.cmake)

# Add sources to executable/library
target_sources(${PROJECT_NAME} PRIVATE
  # User defined sources
  "${LL_LIBRARY_DIR}/CMSIS/Device/ST/STM32F4xx/Source/Templates/system_stm32f4xx.c"
  "${LL_LIBRARY_DIR}/STM32F4xx_HAL_Driver/Src/stm32f4xx_ll_adc.c"
  "${LL_LIBRARY_DIR}/STM32F4xx_HAL_Driver/Src/stm32f4xx_ll_crc.c"
  "${LL_LIBRARY_DIR}/STM32F4xx_HAL_Driver/Src/stm32f4xx_ll_dma.c"
  "${LL_LIBRARY_DIR}/STM32F4xx_HAL_Driver/Src/stm32f4xx_ll_exti.c"
  "${LL_LIBRARY_DIR}/STM32F4xx_HAL_Driver/Src/stm32f4xx_ll_gpio.c"
  "${LL_LIBRARY_DIR}/STM32F4xx_HAL_Driver/Src/stm32f4xx_ll_i2c.c"
  "${LL_LIBRARY_DIR}/STM32F4xx_HAL_Driver/Src/stm32f4xx_ll_pwr.c"
  "${LL_LIBRARY_DIR}/STM32F4xx_HAL_Driver/Src/stm32f4xx_ll_rcc.c"
  "${LL_LIBRARY_DIR}/STM32F4xx_HAL_Driver/Src/stm32f4xx_ll_rtc.c"
  "${LL_LIBRARY_DIR}/STM32F4xx_HAL_Driver/Src/stm32f4xx_ll_spi.c"
  "${LL_LIBRARY_DIR}/STM32F4xx_HAL_Driver/Src/stm32f4xx_ll_tim.c"
  "${LL_LIBRARY_DIR}/STM32F4xx_HAL_Driver/Src/stm32f4xx_ll_usart.c"
  "${LL_LIBRARY_DIR}/STM32F4xx_HAL_Driver/Src/stm32f4xx_ll_utils.c"
)

# Add include directories
target_include_directories(${PROJECT_NAME} PRIVATE
  # User defined include directories
  "${LL_LIBRARY_DIR}/CMSIS/Include"
  "${LL_LIBRARY_DIR}/CMSIS/Device/ST/STM32F4xx/Include"
  "${LL_LIBRARY_DIR}/STM32F4xx_HAL_Driver/Inc"
)

# Compiler options
target_compile_options(${PROJECT_NAME} PRIVATE
  # User defined compiler options
)

# Add additional defined symbols
target_compile_definitions(${PROJECT_NAME} PRIVATE
  # Add additional defined symbols here
  STM32F401xC
  USE_FULL_LL_DRIVER
)

# Linker options
target_link_options(${PROJECT_NAME} PRIVATE 
  # User defined linker options
)

# Add additional linker search directories
target_link_directories(${PROJECT_NAME} PRIVATE
  # Add additional linker search directories here
)

# Add additional linker libraries
target_link_libraries(${PROJECT_NAME} PRIVATE
  # Add additional linker libraries here
)
