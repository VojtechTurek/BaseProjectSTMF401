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

# Add every C source from Src/ (recursively). CONFIGURE_DEPENDS makes Ninja
# re-run the glob on build, so new .c files are picked up automatically.
file(GLOB_RECURSE USER_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/Src/*.c"
)
# Skip files already added by cmake/files.cmake and the stale F0 interrupt file
list(REMOVE_ITEM USER_SOURCES
  "${CMAKE_CURRENT_SOURCE_DIR}/Src/main.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/Src/syscall.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/Src/sysmem.c"
  "${CMAKE_CURRENT_SOURCE_DIR}/Src/stm32f0xx_it.c"
)

# All LL driver sources of the STM32F4xx LL library.
# CONFIGURE_DEPENDS re-runs the glob on build, so new modules are picked up.
file(GLOB LL_SOURCES CONFIGURE_DEPENDS
  "${LL_LIBRARY_DIR}/STM32F4xx_HAL_Driver/Src/stm32f4xx_ll_*.c"
)

# Add sources to executable/library
target_sources(${PROJECT_NAME} PRIVATE
  # User defined sources
  ${USER_SOURCES}
  ${LL_SOURCES}
  "${LL_LIBRARY_DIR}/CMSIS/Device/ST/STM32F4xx/Source/Templates/system_stm32f4xx.c"
)

# All subdirectories of Inc/ are added as include paths automatically.
file(GLOB_RECURSE USER_INCLUDE_FILES CONFIGURE_DEPENDS LIST_DIRECTORIES true
  "${CMAKE_CURRENT_SOURCE_DIR}/Inc/*")
set(USER_INCLUDE_DIRS "")
foreach(_inc_entry IN LISTS USER_INCLUDE_FILES)
  if(IS_DIRECTORY "${_inc_entry}")
    list(APPEND USER_INCLUDE_DIRS "${_inc_entry}")
  endif()
endforeach()

# Add include directories
target_include_directories(${PROJECT_NAME} PRIVATE
  # User defined include directories
  "${CMAKE_CURRENT_SOURCE_DIR}/Inc"
  ${USER_INCLUDE_DIRS}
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
