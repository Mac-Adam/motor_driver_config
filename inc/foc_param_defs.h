/*
 * foc_param_defs.h
 *
 * Single Source of Truth (X-Macro) for all runtime-configurable FOC parameters.
 * Used to generate:
 *   - CAN_ParamId_t enum
 *   - Slave descriptor table in foc_lib (controller_config.c)
 *   - Master profile upload table in stm32_can_lib (slave_driver.c)
 */

#ifndef INC_MOTOR_DRIVER_CONFIG_FOC_PARAM_DEFS_H_
#define INC_MOTOR_DRIVER_CONFIG_FOC_PARAM_DEFS_H_

#include "foc_config_types.h"

/*
 * X(ENUM_NAME, ID, FIELD_PATH, VALUE_TYPE, DIRTY_FLAGS, MIN_VAL, MAX_VAL, CLI_NAME)
 */
#define FOC_PARAM_LIST(X) \
    /* Motor & Encoder (0x0100..) */ \
    X(CAN_PARAM_ENCODER_TYPE,          0x0100, encoder_type,                  CAN_PARAM_UINT32, CFG_DIRTY_ENCODER | CFG_DIRTY_ALIGNMENT, 0.0f,  1.0f,     "encoder_type") \
    X(CAN_PARAM_MOTOR_POLE_PAIRS,      0x0101, motor.pole_pairs,              CAN_PARAM_UINT32, CFG_DIRTY_ALIGNMENT,                     1.0f,  64.0f,    "pole_pairs") \
    X(CAN_PARAM_MOTOR_KT,              0x0102, motor.torque_constant_kt,      CAN_PARAM_FLOAT,  CFG_DIRTY_LIMITS,                        0.0f,  10.0f,    "kt") \
    X(CAN_PARAM_MOTOR_KV,              0x0103, motor.velocity_constant_kv,    CAN_PARAM_FLOAT,  CFG_DIRTY_LIMITS,                        0.0f,  10000.0f, "kv") \
    X(CAN_PARAM_MOTOR_ALIGN_VOLTAGE,   0x0104, motor.align_voltage,           CAN_PARAM_FLOAT,  CFG_DIRTY_NONE,                          0.05f, 24.0f,    "align_voltage") \
    X(CAN_PARAM_MOTOR_INVERT_DIR,      0x0105, motor.invert_direction,        CAN_PARAM_BOOL,   CFG_DIRTY_NONE,                          0.0f,  1.0f,     "invert_direction") \
    X(CAN_PARAM_ENCODER_INC_PPR,       0x0106, encoder_inc.ppr,               CAN_PARAM_UINT32, CFG_DIRTY_ENCODER | CFG_DIRTY_ALIGNMENT, 1.0f,  16384.0f, "encoder_ppr") \
    X(CAN_PARAM_ENCODER_INC_MULT,      0x0107, encoder_inc.quadrature_mult,   CAN_PARAM_UINT32, CFG_DIRTY_ENCODER | CFG_DIRTY_ALIGNMENT, 1.0f,  4.0f,     "encoder_mult") \
    \
    /* Control Gains (0x0200..) */ \
    X(CAN_PARAM_GAIN_KP_ID,            0x0200, gains.kp_id,                   CAN_PARAM_FLOAT,  CFG_DIRTY_GAINS,                         0.0f,  1000.0f,   "kp_id") \
    X(CAN_PARAM_GAIN_KI_ID,            0x0201, gains.ki_id,                   CAN_PARAM_FLOAT,  CFG_DIRTY_GAINS,                         0.0f,  100000.0f, "ki_id") \
    X(CAN_PARAM_GAIN_KP_IQ,            0x0202, gains.kp_iq,                   CAN_PARAM_FLOAT,  CFG_DIRTY_GAINS,                         0.0f,  1000.0f,   "kp_iq") \
    X(CAN_PARAM_GAIN_KI_IQ,            0x0203, gains.ki_iq,                   CAN_PARAM_FLOAT,  CFG_DIRTY_GAINS,                         0.0f,  100000.0f, "ki_iq") \
    X(CAN_PARAM_GAIN_KP_SPEED,         0x0204, gains.kp_speed,                CAN_PARAM_FLOAT,  CFG_DIRTY_GAINS,                         0.0f,  100.0f,    "kp_speed") \
    X(CAN_PARAM_GAIN_KI_SPEED,         0x0205, gains.ki_speed,                CAN_PARAM_FLOAT,  CFG_DIRTY_GAINS,                         0.0f,  1000.0f,   "ki_speed") \
    X(CAN_PARAM_GAIN_KP_POS,           0x0206, gains.kp_pos,                  CAN_PARAM_FLOAT,  CFG_DIRTY_GAINS,                         0.0f,  1000.0f,   "kp_pos") \
    X(CAN_PARAM_GAIN_KI_POS,           0x0207, gains.ki_pos,                  CAN_PARAM_FLOAT,  CFG_DIRTY_GAINS,                         0.0f,  1000.0f,   "ki_pos") \
    X(CAN_PARAM_GAIN_POS_LIMIT_RAD_S,  0x0208, gains.pos_limit_rad_s,         CAN_PARAM_FLOAT,  CFG_DIRTY_GAINS,                         0.0f,  10000.0f,  "pos_limit_rad_s") \
    X(CAN_PARAM_GAIN_KP_FW,            0x0209, gains.kp_fw,                   CAN_PARAM_FLOAT,  CFG_DIRTY_GAINS,                         0.0f,  100.0f,    "kp_fw") \
    X(CAN_PARAM_GAIN_KI_FW,            0x020A, gains.ki_fw,                   CAN_PARAM_FLOAT,  CFG_DIRTY_GAINS,                         0.0f,  100000.0f, "ki_fw") \
    X(CAN_PARAM_GAIN_LIMIT_FW,         0x020B, gains.limit_fw,                CAN_PARAM_FLOAT,  CFG_DIRTY_GAINS,                         0.0f,  100.0f,    "limit_fw") \
    \
    /* Limits (0x0300..) */ \
    X(CAN_PARAM_LIMIT_VOLTAGE_SUPPLY,  0x0300, limits.voltage_supply,         CAN_PARAM_FLOAT,  CFG_DIRTY_LIMITS | CFG_DIRTY_GAINS,      5.0f,  80.0f,     "voltage_supply") \
    X(CAN_PARAM_LIMIT_OVERVOLTAGE,     0x0301, limits.overvoltage_threshold,  CAN_PARAM_FLOAT,  CFG_DIRTY_LIMITS,                        0.0f,  100.0f,    "overvoltage") \
    X(CAN_PARAM_LIMIT_UNDERVOLTAGE,    0x0302, limits.undervoltage_threshold, CAN_PARAM_FLOAT,  CFG_DIRTY_LIMITS,                        0.0f,  80.0f,     "undervoltage") \
    X(CAN_PARAM_LIMIT_CURRENT_A,       0x0303, limits.current_limit_A,        CAN_PARAM_FLOAT,  CFG_DIRTY_LIMITS | CFG_DIRTY_GAINS,      0.1f,  200.0f,    "current_limit") \
    X(CAN_PARAM_LIMIT_SPEED_RPM,       0x0304, limits.speed_limit_rpm,        CAN_PARAM_FLOAT,  CFG_DIRTY_LIMITS,                        0.0f,  50000.0f,  "speed_limit") \
    X(CAN_PARAM_LIMIT_MOTOR_MAX_TEMP,  0x0305, limits.motor_max_temp_c,       CAN_PARAM_FLOAT,  CFG_DIRTY_LIMITS,                        20.0f, 150.0f,    "motor_max_temp") \
    X(CAN_PARAM_LIMIT_MOSFET_MAX_TEMP, 0x0306, limits.mosfet_max_temp_c,      CAN_PARAM_FLOAT,  CFG_DIRTY_LIMITS,                        20.0f, 150.0f,    "mosfet_max_temp") \
    \
    /* Brake Chopper (0x0400..) */ \
    X(CAN_PARAM_BRAKE_ENABLED,         0x0400, brake_chopper.enabled,         CAN_PARAM_BOOL,   CFG_DIRTY_BRAKE,                         0.0f,  1.0f,      "brake_enabled") \
    X(CAN_PARAM_BRAKE_DUTY_MAX,        0x0401, brake_chopper.duty_max,        CAN_PARAM_FLOAT,  CFG_DIRTY_BRAKE,                         0.0f,  1.0f,      "brake_duty_max") \
    X(CAN_PARAM_BRAKE_V_ON,            0x0402, brake_chopper.v_on,            CAN_PARAM_FLOAT,  CFG_DIRTY_BRAKE,                         5.0f,  90.0f,     "brake_v_on") \
    X(CAN_PARAM_BRAKE_V_TARGET,        0x0403, brake_chopper.v_target,        CAN_PARAM_FLOAT,  CFG_DIRTY_BRAKE,                         5.0f,  90.0f,     "brake_v_target") \
    X(CAN_PARAM_BRAKE_V_OFF,           0x0404, brake_chopper.v_off,           CAN_PARAM_FLOAT,  CFG_DIRTY_BRAKE,                         5.0f,  90.0f,     "brake_v_off") \
    X(CAN_PARAM_BRAKE_TEMP_MAX_TRIP,   0x0405, brake_chopper.temp_max_trip,   CAN_PARAM_FLOAT,  CFG_DIRTY_BRAKE,                         20.0f, 200.0f,    "brake_temp_max_trip") \
    X(CAN_PARAM_BRAKE_TEMP_HYST,       0x0406, brake_chopper.temp_hyst,       CAN_PARAM_FLOAT,  CFG_DIRTY_BRAKE,                         1.0f,  50.0f,     "brake_temp_hyst") \
    X(CAN_PARAM_BRAKE_KP,              0x0407, brake_chopper.kp,              CAN_PARAM_FLOAT,  CFG_DIRTY_BRAKE,                         0.0f,  100.0f,    "brake_kp") \
    X(CAN_PARAM_BRAKE_KI,              0x0408, brake_chopper.ki,              CAN_PARAM_FLOAT,  CFG_DIRTY_BRAKE,                         0.0f,  100.0f,    "brake_ki") \
    X(CAN_PARAM_BRAKE_R_OHM,           0x0409, brake_chopper.r_ohm,           CAN_PARAM_FLOAT,  CFG_DIRTY_BRAKE,                         0.1f,  1000.0f,   "brake_r_ohm") \
    \
    /* DRV8353 Driver (0x0500..) */ \
    X(CAN_PARAM_DRV_CSA_GAIN,          0x0500, drv8353.csa_gain,              CAN_PARAM_UINT32, CFG_DIRTY_DRV8353,                       0.0f,  3.0f,      "drv_csa_gain") \
    X(CAN_PARAM_DRV_IDRIVEP_HS,        0x0501, drv8353.idrivep_hs,            CAN_PARAM_UINT32, CFG_DIRTY_DRV8353,                       1.0f,  15.0f,     "drv_idrivep_hs") \
    X(CAN_PARAM_DRV_IDRIVEN_HS,        0x0502, drv8353.idriven_hs,            CAN_PARAM_UINT32, CFG_DIRTY_DRV8353,                       1.0f,  15.0f,     "drv_idriven_hs") \
    X(CAN_PARAM_DRV_IDRIVEP_LS,        0x0503, drv8353.idrivep_ls,            CAN_PARAM_UINT32, CFG_DIRTY_DRV8353,                       1.0f,  15.0f,     "drv_idrivep_ls") \
    X(CAN_PARAM_DRV_IDRIVEN_LS,        0x0504, drv8353.idriven_ls,            CAN_PARAM_UINT32, CFG_DIRTY_DRV8353,                       1.0f,  15.0f,     "drv_idriven_ls") \
    X(CAN_PARAM_DRV_DRIVE_TIME,        0x0505, drv8353.drive_time,            CAN_PARAM_UINT32, CFG_DIRTY_DRV8353,                       0.0f,  3.0f,      "drv_drive_time") \
    X(CAN_PARAM_DRV_DEAD_TIME,         0x0506, drv8353.dead_time,             CAN_PARAM_UINT32, CFG_DIRTY_DRV8353,                       0.0f,  3.0f,      "drv_dead_time") \
    X(CAN_PARAM_DRV_OCP_LEVEL,         0x0507, drv8353.ocp_level,             CAN_PARAM_UINT32, CFG_DIRTY_DRV8353,                       0.0f,  15.0f,     "drv_ocp_level") \
    X(CAN_PARAM_DRV_OCP_MODE,          0x0508, drv8353.ocp_mode,              CAN_PARAM_UINT32, CFG_DIRTY_DRV8353,                       0.0f,  3.0f,      "drv_ocp_mode") \
    X(CAN_PARAM_DRV_OCP_DEG,           0x0509, drv8353.ocp_deg,               CAN_PARAM_UINT32, CFG_DIRTY_DRV8353,                       0.0f,  3.0f,      "drv_ocp_deg")

typedef enum
{
#define X(name, id, field, vtype, dflag, minv, maxv, cli) name = (id),
    FOC_PARAM_LIST(X)
#undef X
} CAN_ParamId_t;

#endif /* INC_MOTOR_DRIVER_CONFIG_FOC_PARAM_DEFS_H_ */
