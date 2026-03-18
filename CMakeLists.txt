cmake_minimum_required(VERSION 3.22)

project(les56 C ASM)

set(CMAKE_C_STANDARD 11)

add_executable(${PROJECT_NAME})

target_sources(${PROJECT_NAME} PRIVATE
        Core/Src/main.c
        Drivers/CMSIS/Device/ST/STM32C0xx/Source/system_stm32c0xx.c
        startup_stm32c031xx.s
)

target_include_directories(${PROJECT_NAME} PRIVATE
        Core/Inc
        Drivers/CMSIS/Include
        Drivers/CMSIS/Device/ST/STM32C0xx/Include
)

target_compile_definitions(${PROJECT_NAME} PRIVATE
        STM32C031xx
)

target_link_libraries(${PROJECT_NAME}
        ${TOOLCHAIN_LINK_LIBRARIES}
)

set_target_properties(${PROJECT_NAME} PROPERTIES
        SUFFIX ".elf"
)
