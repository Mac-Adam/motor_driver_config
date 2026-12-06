# motor_driver_config

Shared configuration submodule (pure C, zero dependencies on STM32 HAL, FreeRTOS, or `foc_lib`) used by both:
- **Slave** (`foc_lib` + `stm32_can_lib`),
- **Master** (`stm32_can_lib` / `slave_driver`).

## Contents

- `inc/foc_config_types.h` – shared configuration types (`ControllerConfig_t`, `DRV8353_Config_t`, `EncoderType_t`, `CAN_ParamType_t`, `CAN_ParamStatus_t`, `CAN_ConfigCmd_t`, `CFG_DIRTY_*` masks).
- `inc/foc_param_defs.h` – X-Macro table `FOC_PARAM_LIST(X)` (Single Source of Truth for `CAN_ParamId_t`, Slave parameter descriptor table, and Master profile upload loop).
- `inc/robot_topology.h` + `src/robot_topology.c` – logical robot roles (`SlaveRole_t`) and `SLAVE_NODE_IDS[]` ↔ CAN Node ID mapping.
- `inc/node_profiles.h` + `src/node_profiles.c` – node profiles (`PROFILE_NODE_1..5`) and motor templates (`PROFILE_M8325S`, `PROFILE_D5312S`, `PROFILE_TL50M10`, `PROFILE_GM2804`, `PROFILE_TEST`), compile-time selection for Slave (`NodeProfiles_GetActive()`) and runtime lookup for Master (`NodeProfiles_FindByName()`, `NodeProfiles_GetAll()`).

## CMake Integration (Master and Slave)

```cmake
add_subdirectory(
    "${CMAKE_CURRENT_SOURCE_DIR}/../../libs/motor_driver_config"
    "${CMAKE_CURRENT_BINARY_DIR}/../motor_driver_config"
)
```

Add `motor_driver_config` before `stm32_can_lib` (and before `foc_lib` in the Slave project). The Master project only needs to link `stm32_can_lib` (which publicly links `motor_driver_config`) and does not need to include `foc_lib`.
