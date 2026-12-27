cmake_minimum_required(VERSION 3.13)
include(pico_sdk_import.cmake)
project(gassensor C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(gassensor
    src/main.c
    src/lcd1602_i2c/lcd1602_i2c.c
    src/buzzer/buzzer.c
)

target_include_directories(gassensor PRIVATE 
    ${CMAKE_CURRENT_LIST_DIR}/src
)

target_link_libraries(gassensor
    pico_stdlib
    hardware_i2c
    hardware_gpio
    hardware_adc
    hardware_pwm
)

pico_add_extra_outputs(gassensor)