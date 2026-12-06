/*
 * foc_config_types.h
 *
 * Pure C configuration types shared between Master (stm32_can_lib / slave_driver)
 * and Slave (foc_lib). Zero dependencies on STM32 HAL, FreeRTOS, or foc_lib.
 */

#ifndef INC_MOTOR_DRIVER_CONFIG_FOC_CONFIG_TYPES_H_
#define INC_MOTOR_DRIVER_CONFIG_FOC_CONFIG_TYPES_H_

#include <stdint.h>
#include <stdbool.h>

/* =========================================================================
 * Encoder type
 * ========================================================================= */

typedef enum
{
    ENCODER_AS5048A_ABSOLUTE = 0,
    ENCODER_INCREMENTAL      = 1
} EncoderType_t;

/* =========================================================================
 * DRV8353 hardware configuration enums (datasheet bitfield values)
 * ========================================================================= */

typedef enum
{
    DRV8353_PWM_MODE_6PWM        = 0x00,
    DRV8353_PWM_MODE_3PWM        = 0x01,
    DRV8353_PWM_MODE_1PWM        = 0x02,
    DRV8353_PWM_MODE_INDEPENDENT = 0x03
} DRV8353_PWM_Mode_t;

typedef enum
{
    DRV8353_CSA_GAIN_5V  = 0x00, // 00
    DRV8353_CSA_GAIN_10V = 0x01, // 01
    DRV8353_CSA_GAIN_20V = 0x02, // 10
    DRV8353_CSA_GAIN_40V = 0x03  // 11
} DRV8353_CSA_Gain_t;

typedef enum // Peak source gate current (ładowanie bramki)
{
    DRV8353_IDRIVEP_50mA   = 0x01,
    DRV8353_IDRIVEP_100mA  = 0x02,
    DRV8353_IDRIVEP_150mA  = 0x03,
    DRV8353_IDRIVEP_300mA  = 0x04,
    DRV8353_IDRIVEP_350mA  = 0x05,
    DRV8353_IDRIVEP_400mA  = 0x06,
    DRV8353_IDRIVEP_450mA  = 0x07,
    DRV8353_IDRIVEP_550mA  = 0x08,
    DRV8353_IDRIVEP_600mA  = 0x09,
    DRV8353_IDRIVEP_650mA  = 0x0A,
    DRV8353_IDRIVEP_700mA  = 0x0B,
    DRV8353_IDRIVEP_850mA  = 0x0C,
    DRV8353_IDRIVEP_900mA  = 0x0D,
    DRV8353_IDRIVEP_950mA  = 0x0E,
    DRV8353_IDRIVEP_1000mA = 0x0F
} DRV8353_IDRIVEP_t;

typedef enum // Peak sink gate current (rozładowywanie bramki)
{
    DRV8353_IDRIVEN_100mA  = 0x01,
    DRV8353_IDRIVEN_200mA  = 0x02,
    DRV8353_IDRIVEN_300mA  = 0x03,
    DRV8353_IDRIVEN_600mA  = 0x04,
    DRV8353_IDRIVEN_700mA  = 0x05,
    DRV8353_IDRIVEN_800mA  = 0x06,
    DRV8353_IDRIVEN_900mA  = 0x07,
    DRV8353_IDRIVEN_1100mA = 0x08,
    DRV8353_IDRIVEN_1200mA = 0x09,
    DRV8353_IDRIVEN_1300mA = 0x0A,
    DRV8353_IDRIVEN_1400mA = 0x0B,
    DRV8353_IDRIVEN_1700mA = 0x0C,
    DRV8353_IDRIVEN_1800mA = 0x0D,
    DRV8353_IDRIVEN_1900mA = 0x0E,
    DRV8353_IDRIVEN_2000mA = 0x0F
} DRV8353_IDRIVEN_t;

typedef enum
{
    DRV8353_DEADTIME_50ns  = 0x00,
    DRV8353_DEADTIME_100ns = 0x01,
    DRV8353_DEADTIME_200ns = 0x02,
    DRV8353_DEADTIME_400ns = 0x03
} DRV8353_DeadTime_t;

typedef enum
{
    DRV8353_DRIVETIME_500ns  = 0x00,
    DRV8353_DRIVETIME_1000ns = 0x01,
    DRV8353_DRIVETIME_2000ns = 0x02,
    DRV8353_DRIVETIME_4000ns = 0x03
} DRV8353_DriveTime_t;

typedef enum
{
    DRV8353_VDS_OCP_60mV   = 0x00,
    DRV8353_VDS_OCP_70mV   = 0x01,
    DRV8353_VDS_OCP_80mV   = 0x02,
    DRV8353_VDS_OCP_90mV   = 0x03,
    DRV8353_VDS_OCP_100mV  = 0x04,
    DRV8353_VDS_OCP_200mV  = 0x05,
    DRV8353_VDS_OCP_300mV  = 0x06,
    DRV8353_VDS_OCP_400mV  = 0x07,
    DRV8353_VDS_OCP_500mV  = 0x08,
    DRV8353_VDS_OCP_600mV  = 0x09,
    DRV8353_VDS_OCP_700mV  = 0x0A,
    DRV8353_VDS_OCP_800mV  = 0x0B,
    DRV8353_VDS_OCP_900mV  = 0x0C,
    DRV8353_VDS_OCP_1000mV = 0x0D,
    DRV8353_VDS_OCP_1500mV = 0x0E,
    DRV8353_VDS_OCP_2000mV = 0x0F
} DRV8353_VDS_OCP_t;

typedef enum
{
    DRV8353_OCP_DEG_1us = 0x00,
    DRV8353_OCP_DEG_2us = 0x01,
    DRV8353_OCP_DEG_4us = 0x02,
    DRV8353_OCP_DEG_8us = 0x03
} DRV8353_OCP_Deg_t;

typedef enum
{
    DRV8353_OCP_MODE_LATCHED     = 0x00,
    DRV8353_OCP_MODE_AUTO_RETRY  = 0x01,
    DRV8353_OCP_MODE_REPORT_ONLY = 0x02,
    DRV8353_OCP_MODE_NO_ACTION   = 0x03
} DRV8353_OCP_Mode_t;

typedef struct
{
    DRV8353_PWM_Mode_t  pwm_mode;
    DRV8353_CSA_Gain_t  csa_gain;
    DRV8353_IDRIVEP_t   idrivep_hs;
    DRV8353_IDRIVEN_t   idriven_hs;
    DRV8353_IDRIVEP_t   idrivep_ls;
    DRV8353_IDRIVEN_t   idriven_ls;
    DRV8353_DeadTime_t  dead_time;
    DRV8353_VDS_OCP_t   ocp_level;
    DRV8353_OCP_Mode_t  ocp_mode;
    DRV8353_OCP_Deg_t   ocp_deg;
    DRV8353_DriveTime_t drive_time;
} DRV8353_Config_t;

/* =========================================================================
 * Unified Controller Configuration Structure
 * ========================================================================= */

typedef struct
{
    uint8_t pole_pairs;
    float   torque_constant_kt;      // Nm/A
    float   velocity_constant_kv;    // RPM/V
    float   align_voltage;           // V (voltage applied during sensor alignment)
    bool    invert_direction;        // false = normal (+1), true = inverted (-1) at user/CAN boundary
} MotorParams_t;

typedef struct
{
    float kp_id;
    float ki_id;
    float kp_iq;
    float ki_iq;

    float kp_speed;
    float ki_speed;

    float kp_pos;
    float ki_pos;
    float pos_limit_rad_s;           // max velocity command from position loop [rad/s]

    float kp_fw;
    float ki_fw;
    float limit_fw;
} ControlGains_t;

typedef struct
{
    float voltage_supply;            // Nominal Vbus [V]
    float overvoltage_threshold;     // Overvoltage trip [V] (0 = auto)
    float undervoltage_threshold;    // Undervoltage trip [V] (0 = auto)
    float current_limit_A;           // Phase current / Iq limit [A]
    float speed_limit_rpm;           // Speed limit [RPM] (0 = auto)
    float motor_max_temp_c;          // Motor overtemp trip [degC]
    float mosfet_max_temp_c;         // MOSFET overtemp trip [degC]
} LimitsConfig_t;

typedef struct
{
    bool  enabled;
    float duty_max;
    float v_on;
    float v_target;
    float v_off;
    float temp_max_trip;
    float temp_hyst;
    float kp;
    float ki;
    float r_ohm;
} BrakeChopperConfig_t;

typedef struct
{
    uint32_t ppr;              // Pulses per revolution (default: 2048 for AMT102-V)
    uint8_t  quadrature_mult;  // Counts per pulse (4 = TI12 quadrature, 2 = TI1)
} IncrementalEncoderConfig_t;

typedef struct
{
    uint8_t              node_id;        // Default CAN Node ID (1..63)
    const char          *name;           // Human-readable profile name
    EncoderType_t        encoder_type;   // ENCODER_INCREMENTAL / ENCODER_AS5048A_ABSOLUTE
    IncrementalEncoderConfig_t encoder_inc;
    MotorParams_t        motor;
    ControlGains_t       gains;
    LimitsConfig_t       limits;
    BrakeChopperConfig_t brake_chopper;
    DRV8353_Config_t     drv8353;
} ControllerConfig_t;

/* =========================================================================
 * Dirty flags (which Slave subsystems need re-init on APPLY)
 * ========================================================================= */

#define CFG_DIRTY_NONE       0U
#define CFG_DIRTY_GAINS      (1U << 0)
#define CFG_DIRTY_LIMITS     (1U << 1)
#define CFG_DIRTY_BRAKE      (1U << 2)
#define CFG_DIRTY_DRV8353    (1U << 3)
#define CFG_DIRTY_ENCODER    (1U << 4)
#define CFG_DIRTY_ALIGNMENT  (1U << 5)
#define CFG_DIRTY_ALL        (CFG_DIRTY_GAINS | CFG_DIRTY_LIMITS | CFG_DIRTY_BRAKE | \
                              CFG_DIRTY_DRV8353 | CFG_DIRTY_ENCODER | CFG_DIRTY_ALIGNMENT)

/* =========================================================================
 * Parameter Protocol Types, Status Codes, Commands & Flags
 * ========================================================================= */

typedef enum
{
    CAN_PARAM_FLOAT  = 0,
    CAN_PARAM_UINT32 = 1,
    CAN_PARAM_BOOL   = 2
} CAN_ParamType_t;

typedef enum
{
    CAN_PARAM_OK               = 0,
    CAN_PARAM_ERR_INVALID_ID   = 1,
    CAN_PARAM_ERR_NOT_IDLE     = 2,
    CAN_PARAM_ERR_OUT_OF_RANGE = 3,
    CAN_PARAM_ERR_TYPE         = 4,
    CAN_PARAM_ERR_HW           = 5,
    CAN_PARAM_ERR_TIMEOUT      = 6
} CAN_ParamStatus_t;

static inline const char *CAN_ParamStatusToStr(uint8_t status)
{
    switch ((CAN_ParamStatus_t)status)
    {
        case CAN_PARAM_OK:               return "OK";
        case CAN_PARAM_ERR_INVALID_ID:   return "ERR_INVALID_ID";
        case CAN_PARAM_ERR_NOT_IDLE:     return "ERR_NOT_IDLE (stop motor first)";
        case CAN_PARAM_ERR_OUT_OF_RANGE: return "ERR_OUT_OF_RANGE";
        case CAN_PARAM_ERR_TYPE:         return "ERR_TYPE";
        case CAN_PARAM_ERR_HW:           return "ERR_HW";
        case CAN_PARAM_ERR_TIMEOUT:      return "ERR_TIMEOUT";
        default:                         return "ERR_UNKNOWN";
    }
}

typedef enum
{
    CAN_CONFIG_CMD_APPLY         = 1,
    CAN_CONFIG_CMD_LOAD_DEFAULTS = 2,
    CAN_CONFIG_CMD_SAVE_FLASH    = 3 // Reserved for future NVM support
} CAN_ConfigCmd_t;

#define CAN_PARAM_FLAG_NONE  0x00U
#define CAN_PARAM_FLAG_APPLY 0x01U

#endif /* INC_MOTOR_DRIVER_CONFIG_FOC_CONFIG_TYPES_H_ */
