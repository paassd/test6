#ifndef _APP_FREERTOS_TASK_H_
#define _APP_FREERTOS_TASK_H_

#include "FreeRTOS.h"
#include "task.h"
#include "Com_debug.h"
#include "Int_IP5305T.h"
#include "Int_SI24R1.h"
#include "App_process_data.h"
#include "App_transmit_data.h"
#include "App_display.h"

/**
 * @brief 启动FreeRTOS操作系统
 * 
 * @param pvParameters 
 */
void App_freeRTOS_start(void);

#endif 
