#ifndef APP_PROCESS_DATA_H_
#define APP_PROCESS_DATA_H_

#include "Com_debug.h"
#include "Int_joystick.h"
#include "Int_key.h"
#include "Com_tool.h"

typedef struct
{
    uint16_t thr;
    uint16_t yaw;
    uint16_t pit;
    uint16_t rol;
    uint16_t shutdown;   //1：关闭 0：不关闭
    uint16_t fix_height; //1：定高 0：不定高
} Remote_Data;

/**
 * @brief 处理按键数据 => 如果有按下 需要进行记录
 * 
 */
void App_process_key_data(void);

/**
 * @brief 处理遥感数据 => 修正极性相位和标准值
 * 
 */
void App_process_joystick_data(void);

#endif // APP_PROCESS_DATA_H_
