/*
 * robot_topology.c
 *
 * Canonical SlaveRole_t <-> CAN Node ID mapping.
 */

#include "robot_topology.h"

const uint8_t SLAVE_NODE_IDS[NUM_SLAVES] = {
    [MOTOR_REACTION_FRONT] = ROBOT_NODE_ID_1,
    [MOTOR_REACTION_BACK]  = ROBOT_NODE_ID_2,
    [MOTOR_DRIVE]         = ROBOT_NODE_ID_3,
    [MOTOR_LEG_LEFT]      = ROBOT_NODE_ID_4,
    [MOTOR_LEG_RIGHT]     = ROBOT_NODE_ID_5,
};

const char *const SLAVE_ROLE_NAMES[NUM_SLAVES] = {
    [MOTOR_REACTION_FRONT] = "reaction_front",
    [MOTOR_REACTION_BACK]  = "reaction_back",
    [MOTOR_DRIVE]         = "drive",
    [MOTOR_LEG_LEFT]      = "leg_left",
    [MOTOR_LEG_RIGHT]     = "leg_right",
};

SlaveRole_t RobotTopology_GetRoleFromId(uint8_t node_id)
{
    for (int i = 0; i < NUM_SLAVES; i++)
    {
        if (SLAVE_NODE_IDS[i] == node_id)
        {
            return (SlaveRole_t)i;
        }
    }
    return NUM_SLAVES;
}

uint8_t RobotTopology_GetNodeId(SlaveRole_t role)
{
    if ((int)role < 0 || role >= NUM_SLAVES)
    {
        return 0U;
    }
    return SLAVE_NODE_IDS[role];
}
