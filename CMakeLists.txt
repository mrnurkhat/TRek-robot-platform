# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0-a4)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico2 CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(TRek C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# Add executable. Default name is the project name, version 0.1

add_executable(TRek 
    app/core0_main.c
    app/core1_main.c
    app/shared_state.c
    app/comm.c

    control/pid.c
    control/balance_controller.c

    bsp/battery_pico.c
    bsp/encoder_pico.c
    bsp/imu_pico.c
    bsp/bluetooth_pico.c
    bsp/driver_pico.c

    drivers/battery_manager/battery_manager.c
    drivers/encoder/encoder.c
    drivers/imu/mpu6050.c
    drivers/bluetooth/hc06.c
    drivers/motor_driver/tb6612.c
)

pico_set_program_name(TRek "TRek")
pico_set_program_version(TRek "0.1")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(TRek 0)
pico_enable_stdio_usb(TRek 1)

pico_generate_pio_header(TRek ${CMAKE_CURRENT_LIST_DIR}/bsp/quadrature_encoder.pio)

# Add the standard library to the build
target_link_libraries(TRek
        pico_stdlib
        pico_multicore
        pico_sync
        hardware_adc
        hardware_pio
        hardware_i2c
        hardware_uart
        hardware_pwm
)

# Add the standard include files to the build
target_include_directories(TRek PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}
        app/
        common/
        bsp/
        control/

        drivers/battery_manager/
        drivers/encoder/
        drivers/imu/
        drivers/bluetooth/
        drivers/motor_driver/
)

pico_add_extra_outputs(TRek)

