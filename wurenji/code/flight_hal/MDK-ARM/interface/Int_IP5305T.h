#ifndef _INT_IP5305T_H_
#define _INT_IP5305T_H_


#include "main.h"
#include "FreeRTOS.h"
#include "task.h"

/**
 * @brief 启动IP5305T
 * 
 */
void Int_IP5305T_start(void);

/**
 * @brief 软件执行关机指令
 * 
 */
void Int_IP5305T_shutdown(void);

#endif // _INT_IP5305T_H_

