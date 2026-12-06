/*
 * robot_topology.c
 *
 * Canonical SlaveRole_t <-> CAN Node ID mapping.
 */

#include "robot_topology.h"

const uint8_t SLAVE_NODE_IDS[NUM_SLAVES] = {
    [FLYWHEEL]    = ROBOT_NODE_ID_FLYWHEEL,
    // [MOTOR_LEFT]  = 2,
    // [MOTOR_RIGHT] = 3,
    [DRIVE_WHEEL] = ROBOT_NODE_ID_DRIVE_WHEEL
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
