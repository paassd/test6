#ifndef INT_JOYSTICK_H
#define INT_JOYSTICK_H

#include "adc.h"


typedef struct
{
    uint16_t thr;
    uint16_t yaw;
    uint16_t pit;
    uint16_t rol;
}Joystick_Struct;


/**
 * @brief 初始化摇杆  打开ADC
 * 
 */
void Int_joystick_init(void);

/**
 * @brief 获取摇杆的值
 * 
 * @return Joystick
 */
void Int_joystick_get(Joystick_Struct *joystick);


#endif // INT_JOYSTICK_H
