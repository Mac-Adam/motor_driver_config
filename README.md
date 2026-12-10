# motor_driver_config

Shared configuration submodule (pure C, zero dependencies on STM32 HAL, FreeRTOS, or `foc_lib`) used as the **Single Source of Truth** by both:
- **Slave** (`foc_lib` + `stm32_can_lib`),
- **Master** (`stm32_can_lib` / `slave_driver`).

Master projects only depend on `stm32_can_lib` + `motor_driver_config` and never need to include `foc_lib`.

## Contents

- `inc/foc_config_types.h` – shared pure-C types (`ControllerConfig_t`, `DRV8353_Config_t`, `EncoderType_t`, `CAN_ParamType_t`, `CAN_ParamStatus_t`, `CAN_ConfigCmd_t`, `CFG_DIRTY_*` masks).
- `inc/foc_param_defs.h` – X-Macro table `FOC_PARAM_LIST(X)` generating:
  - `CAN_ParamId_t` enum (`0x0100..0x0509`),
  - Slave parameter descriptor table (`controller_config.c`),
  - Master profile upload loop (`slave_driver.c`).
- `inc/robot_topology.h` + `src/robot_topology.c` – logical robot roles (`SlaveRole_t`), canonical CAN Node IDs (`ROBOT_NODE_ID_*`), and `SLAVE_NODE_IDS[]` lookup helpers.
- `inc/node_profiles.h` + `src/node_profiles.c` – single Flash definition of all node profiles (`PROFILE_NODE_1..5`) and motor templates (`PROFILE_M8325S`, `PROFILE_D5312S`, `PROFILE_TL50M10`, `PROFILE_GM2804`, `PROFILE_TEST`), compile-time selection for Slave (`NodeProfiles_GetActive()`) and runtime registry for Master (`NodeProfiles_FindByName()`, `NodeProfiles_GetAll()`, `NodeProfiles_GetByRole()`).

## How Configuration Works

### Wheel-E reaction wheels

Nodes 1 (front) and 2 (rear) use the Tarot TL50M10 motor settings and current
gains with a 2,048 PPR incremental encoder in ×4 mode. Their 48 V profiles use
33.6 V and 52 V cutoffs, a 5 A current limit, a fixed 3,420 rpm speed limit
and a disabled brake chopper. The standalone `tl50m10` template retains its
25 V bench limits. Select `reaction_front` or `reaction_back` for the robot.

### 1. Compile-Time Selection (Slave)
Slave firmware selects its default profile via CMake preset (`-DNODE_PROFILE=NODE_PROFILE_1..5` or a motor template such as `NODE_PROFILE_D5312S`). On boot, `ControllerConfig_Init(NodeProfiles_GetActive())` checks the reserved Flash config page first:
- if a valid CRC32-protected saved config exists in Flash, it loads it into `g_cfg` (preserving the compile-time `node_id`),
- otherwise it falls back to the compile-time preset.

### 2. Runtime Updates & Explicit Flash Persistence (Master ↔ Slave)
- Parameters can be updated over CAN (`DRV_SET_PARAM` / `DRV_GET_PARAM` / `CAN_CONFIG_CMD_APPLY`) while the Slave is in `STATE_IDLE` or `STATE_FAULT`.
- Changes made via `SET_PARAM`, `APPLY`, or `SlaveDriver_UploadProfile()` apply **in RAM only** so they can be verified safely without wearing out Flash.
- Saving the full `ControllerConfig_t` to Flash happens **only on an explicit command**: `CAN_CONFIG_CMD_SAVE_FLASH` (e.g. Master `SlaveDriver_SaveConfig()` / CLI `P <id>` / `U <id> <profile> save`, or Slave UART `S`).
- `CAN_CONFIG_CMD_LOAD_DEFAULTS` (Master CLI `D <id>` / Slave UART `D`) restores the compile-time preset in RAM and erases the Flash config page.

### 3. Adding a New Parameter
1. Add the field to `ControllerConfig_t` in `inc/foc_config_types.h`.
2. Add one `X(...)` entry to `FOC_PARAM_LIST` in `inc/foc_param_defs.h`.
3. If `ControllerConfig_t` layout changes, bump `CFG_FLASH_VERSION` in `foc_lib/App/controller_config.c` so older Flash records cleanly fall back to defaults.

## CMake Integration (Master and Slave)

```cmake
add_subdirectory(
    "${CMAKE_CURRENT_SOURCE_DIR}/../../libs/motor_driver_config"
    "${CMAKE_CURRENT_BINARY_DIR}/../motor_driver_config"
)
```

Add `motor_driver_config` before `stm32_can_lib` (and before `foc_lib` in the Slave project). Both `stm32_can_lib` and `foc_lib` publicly link `motor_driver_config`.
