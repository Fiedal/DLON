cmake_minimum_required(VERSION 3.13...3.27)

include(pico_sdk_import.cmake)

project(rekawica)

pico_sdk_init()

add_executable(rekawica
        mpu.c
        ekf.c
        main.c
        )

target_link_libraries(rekawica pico_stdlib hardware_i2c)

pico_enable_stdio_usb(rekawica 1)

pico_add_extra_outputs(rekawica)
