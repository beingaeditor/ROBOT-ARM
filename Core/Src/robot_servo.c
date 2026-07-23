#include "robot_servo.h"
#include "tim.h"

static uint32_t AngleToPulse(float angle)
{
    if(angle < 0.0f) angle = 0.0f;
    if(angle > 180.0f) angle = 180.0f;

    return (uint32_t)(500.0f + (angle * 2000.0f / 180.0f));
}

void Servo_Init(void)
{
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);

    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);

    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);
}

void Servo_SetAngle(ServoId_t servo, float angle)
{
    uint32_t pulse = AngleToPulse(angle);

    switch(servo)
    {
        case SERVO_BASE:
            __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, pulse);
            break;

        case SERVO_SHOULDER:
            __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, pulse);
            break;

        case SERVO_ELBOW:
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, pulse);
            break;

        case SERVO_SCANNER:
            __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, pulse);
            break;

        case SERVO_WRIST:
            __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, pulse);
            break;

        case SERVO_GRIPPER:
            __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, pulse);
            break;

        default:
            break;
    }
}
