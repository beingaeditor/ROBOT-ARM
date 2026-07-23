#ifndef ROBOT_SERVO_H
#define ROBOT_SERVO_H

#include "main.h"
#include "robot_types.h"

void Servo_Init(void);
void Servo_SetAngle(ServoId_t servo, float angle);

#endif
