#ifndef ROBOT_KINEMATICS_H
#define ROBOT_KINEMATICS_H

typedef struct
{
    float x;
    float y;
    float z;
} RobotPosition;

typedef struct
{
    float base;
    float shoulder;
    float elbow;
} RobotAngles;

RobotPosition FK(RobotAngles angles);
RobotAngles IK(float x, float y, float z);

#endif
