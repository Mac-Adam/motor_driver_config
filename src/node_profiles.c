/*
 * node_profiles.c
 *
 * Single Flash definition of all BLDC FOC controller profiles and
 * lookup helpers shared between Master and Slave.
 */

#include "node_profiles.h"
#include <ctype.h>

#define ROBOT_CFG_PI                 3.14159265358979323846f
#define ROBOT_CFG_RPM_TO_RAD_S(rpm)  ((rpm) * 2.0f * ROBOT_CFG_PI / 60.0f)

/* =========================================================================
 * Profile sterowników węzłów (NODE 1..5)
 * ========================================================================= */

/* NODE 1: Front reaction */
const ControllerConfig_t PROFILE_NODE_1 = {
    .node_id      = ROBOT_NODE_ID_1,
    .name         = "Front reaction",
    .encoder_type = ENCODER_INCREMENTAL,
    .encoder_inc  = ENCODER_INC_DEFAULT_2048,
    .motor = {
        .pole_pairs           = 20,
        .torque_constant_kt   = 0.083f,
        .velocity_constant_kv = 100.0f,
        .align_voltage        = 0.5f,
        .invert_direction     = false,
    },
    .gains = {
        .kp_id           = 0.008f,
        .ki_id           = 10.0f,
        .kp_iq           = 0.008f,
        .ki_iq           = 10.0f,
        .kp_speed        = 0.00089f,
        .ki_speed        = 0.001f,
        .kp_pos          = 10.0f,
        .ki_pos          = 2.0f,
        .pos_limit_rad_s = ROBOT_CFG_RPM_TO_RAD_S(1000.0f),
        .kp_fw           = 0.09155f,
        .ki_fw           = 1500.0f,
        .limit_fw        = 0.5f,
    },
    .limits = {
        .voltage_supply         = 25.0f,
        .overvoltage_threshold  = 0.0f, // 0 = auto (1.20 * voltage_supply)
        .undervoltage_threshold = 0.0f, // 0 = auto (0.70 * voltage_supply)
        .current_limit_A        = 10.0f,
        .speed_limit_rpm        = 0.0f, // 0 = auto (0.75 * Kv * Vmax)
        .motor_max_temp_c       = 60.0f,
        .mosfet_max_temp_c      = 70.0f,
    },
    .brake_chopper = BRAKE_CHOPPER_LAB_25V,
    .drv8353       = DRV8353_CFG_HIGH_POWER_20V,
};

/* NODE 2: Rear reaction */
const ControllerConfig_t PROFILE_NODE_2 = {
    .node_id      = ROBOT_NODE_ID_2,
    .name         = "Rear reaction",
    .encoder_type = ENCODER_INCREMENTAL,
    .encoder_inc  = ENCODER_INC_DEFAULT_2048,
    .motor = {
        .pole_pairs           = 20,
        .torque_constant_kt   = 0.083f,
        .velocity_constant_kv = 100.0f,
        .align_voltage        = 0.5f,
        .invert_direction     = false,
    },
    .gains = {
        .kp_id           = 0.008f,
        .ki_id           = 10.0f,
        .kp_iq           = 0.008f,
        .ki_iq           = 10.0f,
        .kp_speed        = 0.00089f,
        .ki_speed        = 0.001f,
        .kp_pos          = 10.0f,
        .ki_pos          = 2.0f,
        .pos_limit_rad_s = ROBOT_CFG_RPM_TO_RAD_S(1000.0f),
        .kp_fw           = 0.09155f,
        .ki_fw           = 1500.0f,
        .limit_fw        = 0.5f,
    },
    .limits = {
        .voltage_supply         = 25.0f,
        .overvoltage_threshold  = 0.0f,
        .undervoltage_threshold = 0.0f,
        .current_limit_A        = 10.0f,
        .speed_limit_rpm        = 0.0f,
        .motor_max_temp_c       = 60.0f,
        .mosfet_max_temp_c      = 70.0f,
    },
    .brake_chopper = BRAKE_CHOPPER_LAB_25V,
    .drv8353       = DRV8353_CFG_HIGH_POWER_20V,
};

/* NODE 3: Drive */
const ControllerConfig_t PROFILE_NODE_3 = {
    .node_id      = ROBOT_NODE_ID_3,
    .name         = "Drive",
    .encoder_type = ENCODER_INCREMENTAL,
    .encoder_inc  = ENCODER_INC_DEFAULT_2048,
    .motor = {
        .pole_pairs           = 20,
        .torque_constant_kt   = 0.083f,
        .velocity_constant_kv = 100.0f,
        .align_voltage        = 0.5f,
        .invert_direction     = false,
    },
    .gains = {
        .kp_id           = 0.008f,
        .ki_id           = 10.0f,
        .kp_iq           = 0.008f,
        .ki_iq           = 10.0f,
        .kp_speed        = 0.00089f,
        .ki_speed        = 0.001f,
        .kp_pos          = 10.0f,
        .ki_pos          = 2.0f,
        .pos_limit_rad_s = ROBOT_CFG_RPM_TO_RAD_S(1000.0f),
        .kp_fw           = 0.09155f,
        .ki_fw           = 1500.0f,
        .limit_fw        = 0.5f,
    },
    .limits = {
        .voltage_supply         = 25.0f,
        .overvoltage_threshold  = 0.0f,
        .undervoltage_threshold = 0.0f,
        .current_limit_A        = 10.0f,
        .speed_limit_rpm        = 0.0f,
        .motor_max_temp_c       = 60.0f,
        .mosfet_max_temp_c      = 70.0f,
    },
    .brake_chopper = BRAKE_CHOPPER_LAB_25V,
    .drv8353       = DRV8353_CFG_HIGH_POWER_20V,
};

/* NODE 4: Left leg */
const ControllerConfig_t PROFILE_NODE_4 = {
    .node_id      = ROBOT_NODE_ID_4,
    .name         = "Left leg",
    .encoder_type = ENCODER_INCREMENTAL,
    .encoder_inc  = ENCODER_INC_DEFAULT_2048,
    .motor = {
        .pole_pairs           = 20,
        .torque_constant_kt   = 0.083f,
        .velocity_constant_kv = 100.0f,
        .align_voltage        = 0.5f,
        .invert_direction     = false,
    },
    .gains = {
        .kp_id           = 0.008f,
        .ki_id           = 10.0f,
        .kp_iq           = 0.008f,
        .ki_iq           = 10.0f,
        .kp_speed        = 0.00089f,
        .ki_speed        = 0.001f,
        .kp_pos          = 10.0f,
        .ki_pos          = 2.0f,
        .pos_limit_rad_s = ROBOT_CFG_RPM_TO_RAD_S(1000.0f),
        .kp_fw           = 0.09155f,
        .ki_fw           = 1500.0f,
        .limit_fw        = 0.5f,
    },
    .limits = {
        .voltage_supply         = 25.0f,
        .overvoltage_threshold  = 0.0f,
        .undervoltage_threshold = 0.0f,
        .current_limit_A        = 10.0f,
        .speed_limit_rpm        = 0.0f,
        .motor_max_temp_c       = 60.0f,
        .mosfet_max_temp_c      = 70.0f,
    },
    .brake_chopper = BRAKE_CHOPPER_LAB_25V,
    .drv8353       = DRV8353_CFG_HIGH_POWER_20V,
};

/* NODE 5: Right leg */
const ControllerConfig_t PROFILE_NODE_5 = {
    .node_id      = ROBOT_NODE_ID_5,
    .name         = "Right leg",
    .encoder_type = ENCODER_INCREMENTAL,
    .encoder_inc  = ENCODER_INC_DEFAULT_2048,
    .motor = {
        .pole_pairs           = 20,
        .torque_constant_kt   = 0.083f,
        .velocity_constant_kv = 100.0f,
        .align_voltage        = 0.5f,
        .invert_direction     = false,
    },
    .gains = {
        .kp_id           = 0.008f,
        .ki_id           = 10.0f,
        .kp_iq           = 0.008f,
        .ki_iq           = 10.0f,
        .kp_speed        = 0.00089f,
        .ki_speed        = 0.001f,
        .kp_pos          = 10.0f,
        .ki_pos          = 2.0f,
        .pos_limit_rad_s = ROBOT_CFG_RPM_TO_RAD_S(1000.0f),
        .kp_fw           = 0.09155f,
        .ki_fw           = 1500.0f,
        .limit_fw        = 0.5f,
    },
    .limits = {
        .voltage_supply         = 25.0f,
        .overvoltage_threshold  = 0.0f,
        .undervoltage_threshold = 0.0f,
        .current_limit_A        = 10.0f,
        .speed_limit_rpm        = 0.0f,
        .motor_max_temp_c       = 60.0f,
        .mosfet_max_temp_c      = 70.0f,
    },
    .brake_chopper = BRAKE_CHOPPER_LAB_25V,
    .drv8353       = DRV8353_CFG_HIGH_POWER_20V,
};

/* =========================================================================
 * Szablony dla konkretnych silników i profil testowy
 * ========================================================================= */

const ControllerConfig_t PROFILE_M8325S = {
    .node_id      = ROBOT_NODE_ID_1,
    .name         = "M8325S template",
    .encoder_type = ENCODER_INCREMENTAL,
    .encoder_inc  = ENCODER_INC_DEFAULT_2048,
    .motor = {
        .pole_pairs           = 20,
        .torque_constant_kt   = 0.083f,
        .velocity_constant_kv = 100.0f,
        .align_voltage        = 0.5f,
        .invert_direction     = false,
    },
    .gains = {
        .kp_id           = 0.008f,
        .ki_id           = 10.0f,
        .kp_iq           = 0.008f,
        .ki_iq           = 10.0f,
        .kp_speed        = 0.00089f,
        .ki_speed        = 0.001f,
        .kp_pos          = 10.0f,
        .ki_pos          = 2.0f,
        .pos_limit_rad_s = ROBOT_CFG_RPM_TO_RAD_S(1000.0f),
        .kp_fw           = 0.09155f,
        .ki_fw           = 1500.0f,
        .limit_fw        = 0.5f,
    },
    .limits = {
        .voltage_supply         = 25.0f,
        .overvoltage_threshold  = 0.0f,
        .undervoltage_threshold = 0.0f,
        .current_limit_A        = 10.0f,
        .speed_limit_rpm        = 0.0f,
        .motor_max_temp_c       = 60.0f,
        .mosfet_max_temp_c      = 70.0f,
    },
    .brake_chopper = BRAKE_CHOPPER_LAB_25V,
    .drv8353       = DRV8353_CFG_HIGH_POWER_20V,
};

const ControllerConfig_t PROFILE_TL50M10 = {
    .node_id      = ROBOT_NODE_ID_2,
    .name         = "TL50M10 template",
    .encoder_type = ENCODER_INCREMENTAL,
    .encoder_inc  = ENCODER_INC_DEFAULT_2048,
    .motor = {
        .pole_pairs           = 14,
        .torque_constant_kt   = 0.0636f,
        .velocity_constant_kv = 130.0f,
        .align_voltage        = 1.5f,
        .invert_direction     = false,
    },
    .gains = {
        .kp_id           = 0.20f,
        .ki_id           = 740.0f,
        .kp_iq           = 0.20f,
        .ki_iq           = 740.0f,
        .kp_speed        = 0.00089f,
        .ki_speed        = 0.001f,
        .kp_pos          = 10.0f,
        .ki_pos          = 2.0f,
        .pos_limit_rad_s = ROBOT_CFG_RPM_TO_RAD_S(1000.0f),
        .kp_fw           = 0.09155f,
        .ki_fw           = 1500.0f,
        .limit_fw        = 0.5f,
    },
    .limits = {
        .voltage_supply         = 25.0f,
        .overvoltage_threshold  = 0.0f,
        .undervoltage_threshold = 0.0f,
        .current_limit_A        = 10.0f,
        .speed_limit_rpm        = 0.0f,
        .motor_max_temp_c       = 60.0f,
        .mosfet_max_temp_c      = 70.0f,
    },
    .brake_chopper = BRAKE_CHOPPER_DISABLED,
    .drv8353       = DRV8353_CFG_HIGH_POWER_20V,
};

const ControllerConfig_t PROFILE_GM2804 = {
    .node_id      = ROBOT_NODE_ID_2,
    .name         = "GM2804 template",
    .encoder_type = ENCODER_AS5048A_ABSOLUTE,
    .encoder_inc  = ENCODER_INC_DEFAULT_2048,
    .motor = {
        .pole_pairs           = 7,
        .torque_constant_kt   = 0.0306f,
        .velocity_constant_kv = 168.0f,
        .align_voltage        = 4.0f,
        .invert_direction     = false,
    },
    .gains = {
        .kp_id           = 1.2f,
        .ki_id           = 200.0f,
        .kp_iq           = 1.2f,
        .ki_iq           = 200.0f,
        .kp_speed        = 0.00089f,
        .ki_speed        = 0.001f,
        .kp_pos          = 10.0f,
        .ki_pos          = 2.0f,
        .pos_limit_rad_s = ROBOT_CFG_RPM_TO_RAD_S(1000.0f),
        .kp_fw           = 0.09155f,
        .ki_fw           = 1500.0f,
        .limit_fw        = 0.5f,
    },
    .limits = {
        .voltage_supply         = 25.0f,
        .overvoltage_threshold  = 0.0f,
        .undervoltage_threshold = 0.0f,
        .current_limit_A        = 5.0f,
        .speed_limit_rpm        = 0.0f,
        .motor_max_temp_c       = 60.0f,
        .mosfet_max_temp_c      = 70.0f,
    },
    .brake_chopper = BRAKE_CHOPPER_DISABLED,
    .drv8353       = DRV8353_CFG_LOW_POWER_40V,
};

const ControllerConfig_t PROFILE_D5312S = {
    .node_id      = ROBOT_NODE_ID_2,
    .name         = "D5312S template",
    .encoder_type = ENCODER_INCREMENTAL,
    .encoder_inc  = ENCODER_INC_DEFAULT_2048,
    .motor = {
        .pole_pairs           = 7,
        .torque_constant_kt   = 0.025f,
        .velocity_constant_kv = 330.0f,
        .align_voltage        = 0.5f,
        .invert_direction     = false,
    },
    .gains = {
        .kp_id           = 0.32f,
        .ki_id           = 5.0f,
        .kp_iq           = 0.32f,
        .ki_iq           = 5.0f,
        .kp_speed        = 0.00089f,
        .ki_speed        = 0.001f,
        .kp_pos          = 10.0f,
        .ki_pos          = 2.0f,
        .pos_limit_rad_s = ROBOT_CFG_RPM_TO_RAD_S(1000.0f),
        .kp_fw           = 0.09155f,
        .ki_fw           = 1500.0f,
        .limit_fw        = 0.5f,
    },
    .limits = {
        .voltage_supply         = 25.0f,
        .overvoltage_threshold  = 0.0f,
        .undervoltage_threshold = 0.0f,
        .current_limit_A        = 10.0f,
        .speed_limit_rpm        = 0.0f,
        .motor_max_temp_c       = 60.0f,
        .mosfet_max_temp_c      = 70.0f,
    },
    .brake_chopper = BRAKE_CHOPPER_DISABLED,
    .drv8353       = DRV8353_CFG_HIGH_POWER_20V,
};

/* 8-inch 48V servo hub motor wheel (Kukirin-style, 15 PP, 10240 PPR -> 40960 CPR) */
const ControllerConfig_t PROFILE_KUKIRIN = {
    .node_id      = ROBOT_NODE_ID_2,
    .name         = "Kukirin 8in Hub 48V",
    .encoder_type = ENCODER_INCREMENTAL,
    .encoder_inc  = ENCODER_INC_10240,
    .motor = {
        .pole_pairs           = 15,
        .torque_constant_kt   = 0.66f,   // ~8.27 / Kv (5 Nm @ ~7.6 A, 10 Nm peak @ ~15 A)
        .velocity_constant_kv = 12.5f,   // ~600 RPM @ 48 V
        .align_voltage        = 4.0f,
        .invert_direction     = false,
    },
    .gains = {
        .kp_id           = 1.20f,        // Tuned from 10kHz step test (Rs~0.255 Ohm, Ls~0.48 mH)
        .ki_id           = 700.0f,
        .kp_iq           = 1.20f,
        .ki_iq           = 700.0f,
        .kp_speed        = 0.020f,
        .ki_speed        = 0.100f,
        .kp_pos          = 5.0f,
        .ki_pos          = 1.0f,
        .pos_limit_rad_s = ROBOT_CFG_RPM_TO_RAD_S(300.0f),
        .kp_fw           = 0.09155f,
        .ki_fw           = 1500.0f,
        .limit_fw        = 0.5f,
    },
    .limits = {
        .voltage_supply         = 25.0f, // Lab PSU default; switch to 48.0f for 48V battery
        .overvoltage_threshold  = 0.0f,  // 0 = auto (1.20 * voltage_supply)
        .undervoltage_threshold = 0.0f,  // 0 = auto (0.70 * voltage_supply)
        .current_limit_A        = 15.0f,
        .speed_limit_rpm        = 0.0f,  // 0 = auto (0.75 * Kv * Vmax)
        .motor_max_temp_c       = 60.0f,
        .mosfet_max_temp_c      = 70.0f,
    },
    .brake_chopper = BRAKE_CHOPPER_DISABLED,
    .drv8353       = DRV8353_CFG_HIGH_POWER_20V,
};

const ControllerConfig_t PROFILE_TEST = {
    .node_id      = ROBOT_NODE_ID_2,
    .name         = "TEST profile",
    .encoder_type = ENCODER_INCREMENTAL,
    .encoder_inc  = ENCODER_INC_DEFAULT_2048,
    .motor = {
        .pole_pairs           = 20,
        .torque_constant_kt   = 0.083f,
        .velocity_constant_kv = 100.0f,
        .align_voltage        = 0.6f,
        .invert_direction     = false,
    },
    .gains = {
        .kp_id           = 0.011f,
        .ki_id           = 12.0f,
        .kp_iq           = 0.011f,
        .ki_iq           = 12.0f,
        .kp_speed        = 0.0010f,
        .ki_speed        = 0.0020f,
        .kp_pos          = 10.0f,
        .ki_pos          = 2.0f,
        .pos_limit_rad_s = ROBOT_CFG_RPM_TO_RAD_S(1000.0f),
        .kp_fw           = 0.09155f,
        .ki_fw           = 1500.0f,
        .limit_fw        = 0.5f,
    },
    .limits = {
        .voltage_supply         = 25.0f,
        .overvoltage_threshold  = 30.0f,
        .undervoltage_threshold = 17.5f,
        .current_limit_A        = 12.5f,
        .speed_limit_rpm        = 0.0f,
        .motor_max_temp_c       = 65.0f,
        .mosfet_max_temp_c      = 75.0f,
    },
    .brake_chopper = BRAKE_CHOPPER_LAB_25V,
    .drv8353       = DRV8353_CFG_HIGH_POWER_20V,
};

/* =========================================================================
 * Rejestr profili po nazwach CLI i rolach robota
 * ========================================================================= */

static const NodeProfileEntry_t s_profile_registry[] = {
    { "flywheel", &PROFILE_NODE_1  },
    { "drive",    &PROFILE_NODE_3  },
    { "node1",    &PROFILE_NODE_1  },
    { "node2",    &PROFILE_NODE_2  },
    { "node3",    &PROFILE_NODE_3  },
    { "node4",    &PROFILE_NODE_4  },
    { "node5",    &PROFILE_NODE_5  },
    { "m8325s",   &PROFILE_M8325S  },
    { "d5312s",   &PROFILE_D5312S  },
    { "tl50m10",  &PROFILE_TL50M10 },
    { "gm2804",   &PROFILE_GM2804  },
    { "kukirin",  &PROFILE_KUKIRIN },
    { "test",     &PROFILE_TEST    },
};

static bool prv_streq_nocase(const char *a, const char *b)
{
    if (a == NULL || b == NULL)
    {
        return false;
    }
    while (*a && *b)
    {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
        {
            return false;
        }
        a++;
        b++;
    }
    return (*a == '\0' && *b == '\0');
}

const NodeProfileEntry_t *NodeProfiles_GetAll(size_t *out_count)
{
    if (out_count != NULL)
    {
        *out_count = sizeof(s_profile_registry) / sizeof(s_profile_registry[0]);
    }
    return s_profile_registry;
}

const ControllerConfig_t *NodeProfiles_FindByName(const char *cli_name)
{
    for (size_t i = 0; i < sizeof(s_profile_registry) / sizeof(s_profile_registry[0]); i++)
    {
        if (prv_streq_nocase(s_profile_registry[i].cli_name, cli_name))
        {
            return s_profile_registry[i].config;
        }
    }
    for (SlaveRole_t role = 0; role < NUM_SLAVES; ++role)
    {
        if (prv_streq_nocase(SLAVE_ROLE_NAMES[role], cli_name))
        {
            return NodeProfiles_GetByRole(role);
        }
    }
    return NULL;
}

const ControllerConfig_t *NodeProfiles_GetByRole(SlaveRole_t role)
{
    switch (role)
    {
        case MOTOR_REACTION_FRONT: return &PROFILE_NODE_1;
        case MOTOR_REACTION_BACK:  return &PROFILE_NODE_2;
        case MOTOR_DRIVE:          return &PROFILE_NODE_3;
        case MOTOR_LEG_LEFT:       return &PROFILE_NODE_4;
        case MOTOR_LEG_RIGHT:      return &PROFILE_NODE_5;
        default:                   return NULL;
    }
}
