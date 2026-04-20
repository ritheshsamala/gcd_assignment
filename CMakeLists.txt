cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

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

set(PICO_BOARD seeed_xiao_rp2040 CACHE STRING "Board type")

include(pico_sdk_import.cmake)

project(gcd_assignment C CXX ASM)

pico_sdk_init()

add_executable(gcd_assignment
    gcd_assignment.c
)

pico_set_program_name(gcd_assignment "gcd_assignment")
pico_set_program_version(gcd_assignment "0.1")

pico_enable_stdio_uart(gcd_assignment 0)
pico_enable_stdio_usb(gcd_assignment 1)

target_link_libraries(gcd_assignment
    pico_stdlib
)

target_include_directories(gcd_assignment PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
)

pico_add_extra_outputs(gcd_assignment)