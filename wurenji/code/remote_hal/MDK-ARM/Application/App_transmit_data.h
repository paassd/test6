#ifndef __APP_TRANSMIT_DATA_H__
#define __APP_TRANSMIT_DATA_H__

#include "Int_SI24R1.h"
#include "APP_process_data.h"
#include "FreeRTOS.h"
#include "task.h"

#define FRAME_HEAD_CHECK_1 'w'
#define FRAME_HEAD_CHECK_2 'h'
#define FRAME_HEAD_CHECK_3 'w'

/**
 * @brief 自动切换SI24R1的模式 => 将处理好的遥感数据通过无线模块发送出去
 * 
 */
void App_transmit_data(void);


#endif // __APP_TRANSMIT_DATA_H__
