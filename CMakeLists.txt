cmake_minimum_required(VERSION 3.16)

project(sensorhub LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(sensorhub
    src/main.cpp
    src/bh1750_light_sensor.cpp
    src/bmp280_sensor.cpp
    src/gpio.cpp
    src/bh1750.cpp
    include/gpio.hpp
    include/bh1750.hpp
)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GPIOD REQUIRED IMPORTED_TARGET libgpiod)

target_link_libraries(sensorhub PRIVATE PkgConfig::GPIOD)

target_compile_options(sensorhub PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

#cmake -S . -B build
#cmake --build build
#./build/sensorhub