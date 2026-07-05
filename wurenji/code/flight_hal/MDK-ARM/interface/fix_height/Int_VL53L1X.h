#ifndef __INT_VL53L1X__
#define __INT_VL53L1X__

#include "vl53l1_platform.h"
#include "VL53L1X_api.h"
#include "VL53L1X_calibration.h"
#include "FreeRTOS.h"
#include "task.h"

/**
 * @brief 初始化激光测距仪
 * @param None
 * @retval None
 */
void Int_VL53L1X_Init(void);

/**
 * @brief 获取激光测距仪的距离
 * @param None
 * @retval 返回测距距离值
 */
uint16_t Int_VL53L1X_GetDistance(void);
#endif // __INT_VL53L1X__
