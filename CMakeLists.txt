cmake_minimum_required(VERSION 3.16)

project(adxl345_i2c LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

#_____________LIBRARY TARGET___________________
add_library(adxl345_lib
        src/i2c_device.cpp 
        src/adxl345.cpp 
)

target_include_directories(adxl345_lib
    PUBLIC 
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(adxl345_lib PRIVATE
    -Wall -Wextra -Wpedantic
)

#____________EXECUTABLE TARGET____________
add_executable(adxl345 src/main.cpp)
target_link_libraries(adxl345 PRIVATE adxl345_lib)

target_compile_options(adxl345 PRIVATE
    -Wall -Wextra -Wpedantic
)