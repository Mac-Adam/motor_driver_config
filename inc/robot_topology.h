/*
 * robot_topology.h
 *
 * Shared robot CAN topology: logical slave roles and CAN Node ID mapping.
 * Single Source of Truth for both Master (slave_driver) and Slave (node_profiles).
 */

#ifndef INC_MOTOR_DRIVER_CONFIG_ROBOT_TOPOLOGY_H_
#define INC_MOTOR_DRIVER_CONFIG_ROBOT_TOPOLOGY_H_

#include <stdint.h>

/* Canonical CAN Node IDs (1..63) */
#define ROBOT_NODE_ID_1     1U
#define ROBOT_NODE_ID_2     2U
#define ROBOT_NODE_ID_3     3U
#define ROBOT_NODE_ID_4     4U
#define ROBOT_NODE_ID_5     5U

/**
 * @brief Definicja logicznych ról dla każdego silnika w robocie.
 */
typedef enum
{
    MOTOR_REACTION_FRONT = 0,
    MOTOR_REACTION_BACK,
    MOTOR_DRIVE,
    MOTOR_LEG_LEFT,
    MOTOR_LEG_RIGHT,
    NUM_SLAVES    // Liczba aktywnych Slave'ów
} SlaveRole_t;

/**
 * @brief Tablica mapująca rolę logiczną na CAN Node ID.
 */
extern const uint8_t SLAVE_NODE_IDS[NUM_SLAVES];
extern const char *const SLAVE_ROLE_NAMES[NUM_SLAVES];

/**
 * @brief Znajduje rolę slave'a na podstawie jego CAN Node ID.
 * @return SlaveRole_t lub NUM_SLAVES jeśli nie znaleziono.
 */
SlaveRole_t RobotTopology_GetRoleFromId(uint8_t node_id);

/**
 * @brief Zwraca CAN Node ID dla podanej roli (lub 0 jeśli nieprawidłowa rola).
 */
uint8_t RobotTopology_GetNodeId(SlaveRole_t role);

#endif /* INC_MOTOR_DRIVER_CONFIG_ROBOT_TOPOLOGY_H_ */
