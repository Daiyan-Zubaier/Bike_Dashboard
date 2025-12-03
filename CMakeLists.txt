set(CMAKE_TOOLCHAIN_FILE ${CMAKE_CURRENT_SOURCE_DIR}/cmake/arm-none-eabi-gcc.cmake)

# Project
project(bike_dashboard C ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# MCU Settings
set(MCU_FAMILY STM32L4xx)
set(MCU_MODEL STM32L476xx)

# Linker script 
set(LINKER_SCRIPT ${CMAKE_CURRENT_SOURCE_DIR}/STM32L476RETX_FLASH.ld)

# Enable compile_commands.json
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(OUT_DIR "${CMAKE_CURRENT_SOURCE_DIR}/build")
file(MAKE_DIRECTORY ${OUT_DIR})
# -------------------------------------
# Definitions
# -------------------------------------
add_compile_definitions(
    USE_HAL_DRIVER
    ${MCU_MODEL}
)

# -------------------------------------
# Include Directories
# -------------------------------------
file(GLOB_RECURSE WINC1500_HEADERS "${CMAKE_CURRENT_SOURCE_DIR}/Drivers/WINC1500/*.h")
foreach(HEADER ${WINC1500_HEADERS})
    get_filename_component(HEADER_DIR ${HEADER} DIRECTORY)
    list(APPEND WINC1500_INCLUDE_DIRS ${HEADER_DIR})
endforeach()
list(REMOVE_DUPLICATES WINC1500_INCLUDE_DIRS)

include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/Core/Inc
    ${CMAKE_CURRENT_SOURCE_DIR}/Drivers/STM32L4xx_HAL_Driver/Inc
    # ${CMAKE_CURRENT_SOURCE_DIR}/Drivers/STM32L4xx_HAL_Driver/Inc/Legacy
    ${CMAKE_CURRENT_SOURCE_DIR}/Drivers/CMSIS/Device/ST/STM32L4xx/Include
    ${CMAKE_CURRENT_SOURCE_DIR}/Drivers/CMSIS/Include
    ${CMAKE_CURRENT_SOURCE_DIR}/Drivers/Modules/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/Drivers/Common/inc
    ${CMAKE_CURRENT_SOURCE_DIR}/Drivers/WINC1500
    ${WINC1500_INCLUDE_DIRS}
)
# -------------------------------------
# Startup File
# -------------------------------------
set(STARTUP_FILE ${CMAKE_CURRENT_SOURCE_DIR}/Core/Startup/startup_stm32l476retx.s)

if(NOT EXISTS ${STARTUP_FILE})
    message(FATAL_ERROR "Startup file not found at: ${STARTUP_FILE}")
endif()

message(STATUS "Found startup file: ${STARTUP_FILE}")

# -------------------------------------
# Source Files
# -------------------------------------

# Core sources
file(GLOB CORE_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/Core/Src/*.c"
)

# Main source directory
file(GLOB SRC_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/Src/*.c"
)

# HAL Driver sources - only include files that actually exist in the tree
set(HAL_SOURCES)
set(_hal_candidates
    stm32l4xx_hal.c
    stm32l4xx_hal_cortex.c
    stm32l4xx_hal_dma.c
    stm32l4xx_hal_gpio.c
    stm32l4xx_hal_i2c.c
    stm32l4xx_hal_i2c_ex.c
    stm32l4xx_hal_pwr.c
    stm32l4xx_hal_pwr_ex.c
    stm32l4xx_hal_rcc.c
    stm32l4xx_hal_rcc_ex.c
    stm32l4xx_hal_spi.c
    stm32l4xx_hal_uart.c
    stm32l4xx_hal_uart_ex.c
    stm32l4xx_hal_tim.c
    stm32l4xx_hal_tim_ex.c
)

foreach(_f IN LISTS _hal_candidates)
    set(_p "${CMAKE_CURRENT_SOURCE_DIR}/Drivers/STM32L4xx_HAL_Driver/Src/${_f}")
    if(EXISTS ${_p})
        list(APPEND HAL_SOURCES ${_p})
    else()
        message(STATUS "HAL source not found (skipping): ${_p}")
    endif()
endforeach()

# Module sources
file(GLOB MODULE_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/Drivers/Modules/src/*.c"
)

# WINC1500 Driver sources 
file(GLOB WINC1500_DRIVER_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/Drivers/WINC1500/driver/source/*.c"
)

file(GLOB WINC1500_BSP_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/Drivers/WINC1500/bsp/source/*.c"
)

file(GLOB WINC1500_BUS_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/Drivers/WINC1500/bus_wrapper/source/*.c"
)

file(GLOB WINC1500_COMMON_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/Drivers/WINC1500/common/source/*.c"
)

# Combine all sources
set(ALL_SOURCES
    ${STARTUP_FILE}
    ${CORE_SOURCES}
    ${SRC_SOURCES}
    ${HAL_SOURCES}
    ${MODULE_SOURCES}
)

# Add Drivers/Common/src/uart.c to sources so uart_init is linked
list(APPEND ALL_SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/Drivers/Common/src/uart.c
)

list(APPEND ALL_SOURCES
    ${WINC1500_DRIVER_SOURCES}
    ${WINC1500_BSP_SOURCES}
    ${WINC1500_BUS_SOURCES}
    ${WINC1500_COMMON_SOURCES}
)

# Debug: Print found sources
list(LENGTH CORE_SOURCES CORE_COUNT)
list(LENGTH SRC_SOURCES SRC_COUNT)
list(LENGTH MODULE_SOURCES MODULE_COUNT)
list(LENGTH HAL_SOURCES HAL_COUNT)

message(STATUS "Core sources: ${CORE_COUNT}")
message(STATUS "Src sources: ${SRC_COUNT}")
message(STATUS "Module sources: ${MODULE_COUNT}")
message(STATUS "HAL sources: ${HAL_COUNT}")

# Check if we have any sources
list(LENGTH ALL_SOURCES SOURCE_COUNT)
if(SOURCE_COUNT EQUAL 0)
    message(FATAL_ERROR "No source files found!")
endif()

message(STATUS "Total source files: ${SOURCE_COUNT}")

# -------------------------------------
# Executable
# -------------------------------------
add_executable(${PROJECT_NAME}.elf ${ALL_SOURCES})

# -------------------------------------
# Linker
# -------------------------------------
target_link_options(${PROJECT_NAME}.elf PRIVATE
    -T${LINKER_SCRIPT}
    -Wl,-Map=${OUT_DIR}/${PROJECT_NAME}.map
    -Wl,--print-memory-usage
)

# -------------------------------------
# Build hex and bin files
# -------------------------------------
add_custom_command(TARGET ${PROJECT_NAME}.elf POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O ihex $<TARGET_FILE:${PROJECT_NAME}.elf> ${OUT_DIR}/${PROJECT_NAME}.hex
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:${PROJECT_NAME}.elf> ${OUT_DIR}/${PROJECT_NAME}.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:${PROJECT_NAME}.elf>
    COMMENT "Building ${PROJECT_NAME}.hex and ${PROJECT_NAME}.bin"
)

set_target_properties(${PROJECT_NAME}.elf PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${OUT_DIR}
    ARCHIVE_OUTPUT_DIRECTORY ${OUT_DIR}
    LIBRARY_OUTPUT_DIRECTORY ${OUT_DIR}
)