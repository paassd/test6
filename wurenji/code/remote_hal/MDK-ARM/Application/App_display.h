#ifndef APP_DISPLAY_H
#define APP_DISPLAY_H

#include "Int_OLED.h"
#include "Int_SI24R1.h"
#include "APP_process_data.h"

#define LINE1_BEGIN 28
#define LINE2_BEGIN 5
#define LINE3_BEGIN 5
#define LINE4_BEGIN 5

#define BAR1_BEGING 35
#define BAR2_BEGING 47

#define LINE3_BEGIN2 65
#define BAR1_BEGING2 95
#define BAR2_BEGING2 107

#define LINE4_BEGIN2 127

#define Y0 0
#define Y1 14
#define Y2 26
#define Y3 38

/**
 * @brief 初始化显示模块
 * 
 */
void App_display_init(void);

/**
 * @brief 循环执行刷写屏幕
 * 
 */
void App_display_show(void);

#endif // APP_DISPLAY_H  
