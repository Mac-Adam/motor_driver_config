# Pure C shared motor driver configuration library (zero HAL / FreeRTOS / foc_lib dependencies)
add_library(motor_driver_config STATIC
    src/node_profiles.c
    src/robot_topology.c
)

target_include_directories(motor_driver_config PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/inc
)
