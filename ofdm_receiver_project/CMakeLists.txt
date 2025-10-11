cmake_minimum_required(VERSION 3.15)
project(ofdm_receiver_project LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
add_compile_options(-Wall -Wextra -Wpedantic)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)

find_package(Threads REQUIRED)
find_package(yaml-cpp REQUIRED)

include_directories(
    ${PROJECT_SOURCE_DIR}/src
    ${PROJECT_SOURCE_DIR}/src/ps_code/synchronization
    ${PROJECT_SOURCE_DIR}/src/ps_code/channel_estimation
    ${PROJECT_SOURCE_DIR}/src/ps_code/equalization
    ${PROJECT_SOURCE_DIR}/src/ps_code/decoding
    ${PROJECT_SOURCE_DIR}/src/ps_code/framing
    ${PROJECT_SOURCE_DIR}/src/ps_code/bit_processing
    ${PROJECT_SOURCE_DIR}/src/ps_code/io
    ${PROJECT_SOURCE_DIR}/src/ps_code/core
    ${PROJECT_SOURCE_DIR}/src/ps_code/utils
    ${PROJECT_SOURCE_DIR}/src/signal_source
    ${PROJECT_SOURCE_DIR}/src/iio_wrapper
    ${PROJECT_SOURCE_DIR}/src/fpga
    ${PROJECT_SOURCE_DIR}/src/fpga/hw_driver
    ${PROJECT_SOURCE_DIR}/config
    ${PROJECT_SOURCE_DIR}/libraries/kissfft/include
    ${PROJECT_SOURCE_DIR}/libraries/liquid-dsp/include
    ${PROJECT_SOURCE_DIR}/libraries/libiio/include
    ${YAML_CPP_INCLUDE_DIRS}
)

file(GLOB_RECURSE SOURCE_FILES
    ${PROJECT_SOURCE_DIR}/main.cpp
    ${PROJECT_SOURCE_DIR}/src/**/*.cpp
    ${PROJECT_SOURCE_DIR}/src/**/*.c
    ${PROJECT_SOURCE_DIR}/src/**/**/*.cpp
    ${PROJECT_SOURCE_DIR}/config/*.cpp
)

message(STATUS "Source files to compile:")
foreach(file ${SOURCE_FILES})
    message(STATUS "  ${file}")
endforeach()

add_executable(ofdm_receiver ${SOURCE_FILES})

link_directories(
    ${PROJECT_SOURCE_DIR}/libraries/kissfft
    ${PROJECT_SOURCE_DIR}/libraries/liquid-dsp/lib
    ${PROJECT_SOURCE_DIR}/libraries/libiio/lib
)

target_link_libraries(ofdm_receiver
    ${PROJECT_SOURCE_DIR}/libraries/kissfft/libkissfft-float.a
    liquid
    iio
    Threads::Threads
    m
    yaml-cpp
)

target_compile_options(ofdm_receiver PRIVATE -Wall -Wextra -Wpedantic)

install(TARGETS ofdm_receiver RUNTIME DESTINATION bin)
