#ifndef _INT_MOTOR_H_
#define _INT_MOTOR_H_

#include "tim.h"
#include "Com_debug.h"

typedef struct
{
    TIM_HandleTypeDef *tim;
    uint16_t channel;
    int16_t speed; //-32768~32767
}Motor_Struct;

/**
 * @brief 传入的参数其实是比较值   最大为1000   默认值为200
 * 
 * @param speed
 */
void Int_motor_set_speed(Motor_Struct *motor);

/**
 * @brief 启动电机 传入的参数是电机结构体指针
 * 
 * @param motor
 */
void Int_motor_start(Motor_Struct *motor);

#endif // _INT_MOTOR_H_
