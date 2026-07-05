#include "APP_process_data.h"

//遥感数据结构体
Joystick_Struct joystick = {0,0,0,0};
Remote_Data remote_data = {0};

// 区分遥感的控制值和按键的微调值
uint16_t key_pit_offset = 0; //往前飞是正
uint16_t key_rol_offset = 0; //往右飞是正

//记录遥感偏移量
uint16_t thr_offset = 0;
uint16_t yaw_offset = 0;
uint16_t pit_offset = 0;
uint16_t rol_offset = 0;

//校准遥感函数
void App_calibrate_joystick(void)
{
    //零偏校准的逻辑就是减去零偏值
    //首先清空掉按键的微调值
    key_pit_offset = 0;
    key_rol_offset = 0;
    //多次读取求平均值
    int16_t thr_sum = 0;
    int16_t yaw_sum = 0;
    int16_t pit_sum = 0;
    int16_t rol_sum = 0;
    for(int i=0; i<10; i++)
    {
        App_process_joystick_data();
        thr_sum += joystick.thr - 0;
        yaw_sum += joystick.yaw - 500;
        pit_sum += joystick.pit - 500;
        rol_sum += joystick.rol - 500;
        vTaskDelay(10);
    }
    //零偏校准的偏移没有累加效果 会造成两次校准回退的情况
    thr_offset += thr_sum / 10;
    yaw_offset += yaw_sum / 10;
    pit_offset += pit_sum / 10;
    rol_offset += rol_sum / 10;
}


/**
 * @brief 处理按键数据 => 如果有按下 需要进行记录
 * 
 */
void App_process_key_data(void)
{
    Key_type key = Int_key_get();
    //获取按键状态 => 如果进行遥感校准 => 将按键的值设置为0

    if(key == KEY_UP)
    {
        //向前飞微调 => 俯仰角+
        key_pit_offset += 10;
    }
    else if(key == KEY_DOWN)
    {
        //向后飞微调 => 俯仰角-
        key_pit_offset -= 10;
    }
    else if(key == KEY_LEFT)
    {
        //向左飞微调 => 翻滚角-
        key_rol_offset -= 10;
    }
    else if(key == KEY_RIGHT)
    {
        //向右飞微调 => 翻滚角+
        key_rol_offset += 10;
    }
    else if(key == KEY_LEFT_X)
    {
        //按下左上按钮 => 关机
        remote_data.shutdown = 1;
    }
    else if(key == KEY_RIGHT_X)
    {
        //按下右上按钮短按 => 定高
    }
    else if(key == KEY_RIGHT_X_LONG)
    {
        //长按右上按钮长按 => 校准
        //触发校准之后 遥感的值THR为0 其他为500
        App_calibrate_joystick();
    }
}

/**
 * @brief 处理遥感数据 => 修正极性相位和标准值
 * 
 */
void App_process_joystick_data(void)
{
    //如何解决freeRTOS的任务切换问题
    taskENTER_CRITICAL();    //使用临界区解决

    //获取摇杆的值
    Int_joystick_get(&joystick);
    //处理范围和极性 想使用的范围0-1000 => ADC的范围0-4095
    remote_data.thr = 1000 - (joystick.thr * 1000 / 4095);
    remote_data.yaw = 1000 - (joystick.yaw * 1000 / 4095);
    remote_data.pit = 1000 - (joystick.pit * 1000 / 4095);
    remote_data.rol = 1000 - (joystick.rol * 1000 / 4095);
    //处理零偏校准
    remote_data.thr -= thr_offset;
    remote_data.yaw -= yaw_offset;
    remote_data.pit -= pit_offset;
    remote_data.rol -= rol_offset;
    //处理按键微调
    joystick.pit += key_pit_offset;
    joystick.rol += key_rol_offset;
    //计算上偏移值可能超出范围 需要进行限制
    joystick.thr = Com_limit(joystick.thr, 0, 1000);
    joystick.yaw = Com_limit(joystick.yaw, 0, 1000);
    joystick.pit = Com_limit(joystick.pit, 0, 1000);
    joystick.rol = Com_limit(joystick.rol, 0, 1000);       

    //退出临界区
    taskEXIT_CRITICAL();
    //将处理完成的数值赋值给全局变量
    remote_data.thr = joystick.thr;
    remote_data.yaw = joystick.yaw;
    remote_data.pit = joystick.pit;
    remote_data.rol = joystick.rol;

    //打印摇杆的值  使用VOFA展示曲线变化图
    //debug_printf(":%d,%d,%d,%d\n", joystick.thr, joystick.yaw, joystick.pit, joystick.rol);
}


