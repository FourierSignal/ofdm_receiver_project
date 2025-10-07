cmake_minimum_required(VERSION 3.15)
project(OFDM_Receiver_Project LANGUAGES C CXX)

# ==============================
# Compiler and build settings
# ==============================
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_compile_options(-Wall -Wextra -Wpedantic)

# ==============================
# Output directories
# ==============================
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

# ==============================
# External dependencies
# ==============================
find_package(Threads REQUIRED)
find_package(yaml-cpp REQUIRED)   # YAML parser

# ==============================
# Include directories
# ==============================
include_directories(
    ${PROJECT_SOURCE_DIR}/src
    ${PROJECT_SOURCE_DIR}/src/PS_code
    ${PROJECT_SOURCE_DIR}/src/signal_source
    ${PROJECT_SOURCE_DIR}/src/iio_wrapper
    ${PROJECT_SOURCE_DIR}/src/utils
    ${PROJECT_SOURCE_DIR}/src/fpga
    ${PROJECT_SOURCE_DIR}/src/fpga/hw_driver
    ${PROJECT_SOURCE_DIR}/config
    ${PROJECT_SOURCE_DIR}/libraries/kissfft/include
    ${PROJECT_SOURCE_DIR}/libraries/liquid-dsp/include
    ${PROJECT_SOURCE_DIR}/libraries/libiio/include
    ${YAML_CPP_INCLUDE_DIRS}
)

# ==============================
# Source files (recursive)
# ==============================
file(GLOB_RECURSE SOURCE_FILES
    ${PROJECT_SOURCE_DIR}/main.cpp
    ${PROJECT_SOURCE_DIR}/src/**/*.cpp
    ${PROJECT_SOURCE_DIR}/src/**/*.c
    ${PROJECT_SOURCE_DIR}/config/*.cpp
)

message(STATUS "Source files to compile:")
foreach(file ${SOURCE_FILES})
    message(STATUS "  ${file}")
endforeach()

# ==============================
# Executable
# ==============================
add_executable(ofdm_receiver ${SOURCE_FILES})

# ==============================
# Link directories (for prebuilt libs)
# ==============================
link_directories(
    ${PROJECT_SOURCE_DIR}/libraries/kissfft
    ${PROJECT_SOURCE_DIR}/libraries/liquid-dsp/lib
    ${PROJECT_SOURCE_DIR}/libraries/libiio/lib
)

# ==============================
# Link libraries
# ==============================
target_link_libraries(ofdm_receiver
    ${PROJECT_SOURCE_DIR}/libraries/kissfft/libkissfft-float.a   # static
    liquid                                                       # shared
    iio                                                          # shared
    Threads::Threads
    m   # math library
    yaml-cpp   # YAML parser
)

# ==============================
# Compile options for this target
# ==============================
target_compile_options(ofdm_receiver PRIVATE -Wall -Wextra -Wpedantic)

# ==============================
# Installation (optional)
# ==============================
install(TARGETS ofdm_receiver RUNTIME DESTINATION bin)


