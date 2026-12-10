/*
 * node_profiles.h
 *
 * Shared controller node profiles for both:
 *   - Slave compile-time selection (-DNODE_PROFILE=NODE_PROFILE_1..5 / motor preset)
 *   - Master runtime profile upload over CAN (NodeProfiles_FindByName / NodeProfiles_GetAll)
 */

#ifndef INC_MOTOR_DRIVER_CONFIG_NODE_PROFILES_H_
#define INC_MOTOR_DRIVER_CONFIG_NODE_PROFILES_H_

#include <stddef.h>
#include "foc_config_types.h"
#include "robot_topology.h"

/* =========================================================================
 * Wspólne szablony enkodera inkrementalnego
 * ========================================================================= */

#define ENCODER_INC_DEFAULT_2048                                   \
    {                                                              \
        .ppr             = 2048U,                                  \
        .quadrature_mult = 4U                                      \
    }

#define ENCODER_INC_1024                                           \
    {                                                              \
        .ppr             = 1024U,                                  \
        .quadrature_mult = 4U                                      \
    }

#define ENCODER_INC_10240                                          \
    {                                                              \
        .ppr             = 10240U,                                 \
        .quadrature_mult = 4U                                      \
    }

/* =========================================================================
 * Wspólne szablony konfiguracji sprzętowej DRV8353
 * ========================================================================= */

#define DRV8353_CFG_HIGH_POWER_20V                                 \
    {                                                              \
        .pwm_mode   = DRV8353_PWM_MODE_3PWM,                       \
        .csa_gain   = DRV8353_CSA_GAIN_20V,                        \
        .idrivep_hs = DRV8353_IDRIVEP_300mA,                       \
        .idriven_hs = DRV8353_IDRIVEN_600mA,                       \
        .idrivep_ls = DRV8353_IDRIVEP_300mA,                       \
        .idriven_ls = DRV8353_IDRIVEN_600mA,                       \
        .drive_time = DRV8353_DRIVETIME_4000ns,                    \
        .dead_time  = DRV8353_DEADTIME_200ns,                      \
        .ocp_level  = DRV8353_VDS_OCP_500mV,                       \
        .ocp_mode   = DRV8353_OCP_MODE_LATCHED,                    \
        .ocp_deg    = DRV8353_OCP_DEG_8us                          \
    }

#define DRV8353_CFG_LOW_POWER_40V                                  \
    {                                                              \
        .pwm_mode   = DRV8353_PWM_MODE_3PWM,                       \
        .csa_gain   = DRV8353_CSA_GAIN_40V,                        \
        .idrivep_hs = DRV8353_IDRIVEP_150mA,                       \
        .idriven_hs = DRV8353_IDRIVEN_300mA,                       \
        .idrivep_ls = DRV8353_IDRIVEP_150mA,                       \
        .idriven_ls = DRV8353_IDRIVEN_300mA,                       \
        .drive_time = DRV8353_DRIVETIME_1000ns,                    \
        .dead_time  = DRV8353_DEADTIME_100ns,                      \
        .ocp_level  = DRV8353_VDS_OCP_60mV,                        \
        .ocp_mode   = DRV8353_OCP_MODE_LATCHED,                    \
        .ocp_deg    = DRV8353_OCP_DEG_4us                          \
    }

/* =========================================================================
 * Szablony brake choppera (25V lab PSU vs 13S Li-Ion)
 * ========================================================================= */

#define BRAKE_CHOPPER_DISABLED                                     \
    {                                                              \
        .enabled       = false,                                    \
        .duty_max      = 0.95f,                                    \
        .v_on          = 26.2f,                                    \
        .v_target      = 25.8f,                                    \
        .v_off         = 25.6f,                                    \
        .temp_max_trip = 100.0f,                                   \
        .temp_hyst     = 10.0f,                                    \
        .kp            = 0.45f,                                    \
        .ki            = 0.00f,                                    \
        .r_ohm         = 8.0f                                      \
    }

#define BRAKE_CHOPPER_LAB_25V                                      \
    {                                                              \
        .enabled       = true,                                     \
        .duty_max      = 0.95f,                                    \
        .v_on          = 26.2f,                                    \
        .v_target      = 25.8f,                                    \
        .v_off         = 25.6f,                                    \
        .temp_max_trip = 100.0f,                                   \
        .temp_hyst     = 10.0f,                                    \
        .kp            = 0.45f,                                    \
        .ki            = 0.00f,                                    \
        .r_ohm         = 8.0f                                      \
    }

#define BRAKE_CHOPPER_BATTERY_13S                                  \
    {                                                              \
        .enabled       = true,                                     \
        .duty_max      = 0.95f,                                    \
        .v_on          = 55.2f,                                    \
        .v_target      = 54.8f,                                    \
        .v_off         = 54.6f,                                    \
        .temp_max_trip = 100.0f,                                   \
        .temp_hyst     = 10.0f,                                    \
        .kp            = 0.45f,                                    \
        .ki            = 0.00f,                                    \
        .r_ohm         = 8.0f                                      \
    }

/* =========================================================================
 * Profile definitions (defined once in node_profiles.c)
 * ========================================================================= */

extern const ControllerConfig_t PROFILE_NODE_1;
extern const ControllerConfig_t PROFILE_NODE_2;
extern const ControllerConfig_t PROFILE_NODE_3;
extern const ControllerConfig_t PROFILE_NODE_4;
extern const ControllerConfig_t PROFILE_NODE_5;

extern const ControllerConfig_t PROFILE_M8325S;
extern const ControllerConfig_t PROFILE_TL50M10;
extern const ControllerConfig_t PROFILE_GM2804;
extern const ControllerConfig_t PROFILE_D5312S;
extern const ControllerConfig_t PROFILE_KUKIRIN;
extern const ControllerConfig_t PROFILE_TEST;

/* =========================================================================
 * Named profile registry (for Master CLI / runtime selection)
 * ========================================================================= */

typedef struct
{
    const char               *cli_name;
    const ControllerConfig_t *config;
} NodeProfileEntry_t;

/**
 * @brief Zwraca tablicę wszystkich zarejestrowanych profili (wraz z liczbą wpisów).
 */
const NodeProfileEntry_t *NodeProfiles_GetAll(size_t *out_count);

/**
 * @brief Wyszukuje profil po nazwie CLI (bez rozróżniania wielkości liter), np. "flywheel", "d5312s".
 */
const ControllerConfig_t *NodeProfiles_FindByName(const char *cli_name);

/**
 * @brief Zwraca domyślny profil dla podanej roli robota (np. MOTOR_REACTION_FRONT -> PROFILE_NODE_1).
 */
const ControllerConfig_t *NodeProfiles_GetByRole(SlaveRole_t role);

/* =========================================================================
 * Compile-time active profile selection for Slave builds
 * ========================================================================= */

#if defined(NODE_PROFILE_1) || defined(NODE_PROFILE_2) || defined(NODE_PROFILE_3) || \
    defined(NODE_PROFILE_4) || defined(NODE_PROFILE_5) || defined(NODE_PROFILE_GM2804) || \
    defined(NODE_PROFILE_TL50M10) || defined(NODE_PROFILE_D5312S) || defined(NODE_PROFILE_M8325S) || \
    defined(NODE_PROFILE_KUKIRIN) || defined(DEVICE_IS_SLAVE)

static inline const ControllerConfig_t *NodeProfiles_GetActive(void)
{
#if defined(NODE_PROFILE_1)
    return &PROFILE_NODE_1;
#elif defined(NODE_PROFILE_2)
    return &PROFILE_NODE_2;
#elif defined(NODE_PROFILE_3)
    return &PROFILE_NODE_3;
#elif defined(NODE_PROFILE_4)
    return &PROFILE_NODE_4;
#elif defined(NODE_PROFILE_5)
    return &PROFILE_NODE_5;
#elif defined(NODE_PROFILE_GM2804)
    return &PROFILE_GM2804;
#elif defined(NODE_PROFILE_TL50M10)
    return &PROFILE_TL50M10;
#elif defined(NODE_PROFILE_D5312S)
    return &PROFILE_D5312S;
#elif defined(NODE_PROFILE_M8325S)
    return &PROFILE_M8325S;
#elif defined(NODE_PROFILE_KUKIRIN)
    return &PROFILE_KUKIRIN;
#else
    #error "No NODE_PROFILE_x defined! Select a CMake preset (node1-debug .. node5-debug)."
#endif
}

#endif

#endif /* INC_MOTOR_DRIVER_CONFIG_NODE_PROFILES_H_ */
