#include "Int_joystick.h"

uint16_t adc_buff[4] = {0};


/**
 * @brief 初始化摇杆  打开ADC
 * 
 */
void Int_joystick_init(void)
{
    //直接使用HAL库的函数 开启ADC的DMA模式
    //16位数据的地址值 其实是32位 32位的数据的地址值也是32位
    //32单片机 使用的ADC是12位精度 范围0-4095 
    HAL_ADC_Start_DMA(&hadc1, (uint32_t *)adc_buff, 4);
}

/**
 * @brief 获取摇杆的值
 * 
 * @return Joystick
 */
void Int_joystick_get(Joystick_Struct *joystick)
{
    //DMA不依赖于CPU的计算  读取的值是实时保存到adc_buff中的
    //顺序是自定义的RAN234  一定要对齐
    joystick->thr = adc_buff[0];
    joystick->yaw = adc_buff[1];
    joystick->pit = adc_buff[2];
    joystick->rol = adc_buff[3];
}
