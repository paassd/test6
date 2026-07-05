#include "App_freeRTOS_Task.h"

//STM32F103C8T6 SRAM 20K =>分配12K给操作系统



//电源管理任务
void power_task(void *args);

//最小推荐128 => 128*4 = 512B
#define POWER_TASK_STACK_SIZE 128
//最低优先级为0，但不推荐使用，因为0给到了系统空闲任务
#define POWER_TASK_PRIORITY 4
TaskHandle_t power_task_handle;
#define POWER_TASK_PERIOD 10000

//通讯任务
void com_task(void *args);
#define COM_TASK_STACK_SIZE 128
#define COM_TASK_PRIORITY 3
TaskHandle_t com_task_handle;
//任务周期
#define COMM_TASK_PERIOD 10

//按键任务
void key_task(void *args);
#define KEY_TASK_STACK_SIZE 128
#define KEY_TASK_PRIORITY 2
TaskHandle_t key_task_handle;
#define KEY_TASK_PERIOD 20

//遥感任务
void joystick_task(void *args);
#define JOYSTICK_TASK_STACK_SIZE 128
#define JOYSTICK_TASK_PRIORITY 2
TaskHandle_t joystick_task_handle;
#define JOYSTICK_TASK_PERIOD 20

//屏幕任务
void oled_task(void *args);
#define OLED_TASK_STACK_SIZE 128
#define OLED_TASK_PRIORITY 1
TaskHandle_t oled_task_handle;
#define OLED_TASK_PERIOD 100

/**
 * @brief 启动FreeRTOS操作系统
 * 
 * @param pvParameters 
 */
void App_freeRTOS_start(void)
{
    //1.创建电池管理任务
    xTaskCreate(power_task, "power_task", POWER_TASK_STACK_SIZE, NULL, POWER_TASK_PRIORITY, &power_task_handle);
    //2.创建通信任务
    xTaskCreate(com_task, "com_task", COM_TASK_STACK_SIZE, NULL, COM_TASK_PRIORITY, &com_task_handle);
    //3.创建按键任务
    xTaskCreate(key_task, "key_task", KEY_TASK_STACK_SIZE, NULL, KEY_TASK_PRIORITY, &key_task_handle);
    //4.创建摇杆任务
    xTaskCreate(joystick_task, "joystick_task", JOYSTICK_TASK_STACK_SIZE, NULL, JOYSTICK_TASK_PRIORITY, &joystick_task_handle);
    //5.创建屏幕任务
    xTaskCreate(oled_task, "oled_task", OLED_TASK_STACK_SIZE, NULL, OLED_TASK_PRIORITY, &oled_task_handle);
    //启动调度器
    vTaskStartScheduler();
}
void power_task(void *args)
{
    //获取当前的基准时间
    TickType_t xLastWakeTime = xTaskGetTickCount();
    while (1)
    {
        Int_IP5305T_start();
        //每隔10秒执行一次 => 避免自动关机
        vTaskDelayUntil(&xLastWakeTime, POWER_TASK_PERIOD);
    }
}


void joystick_task(void *args)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    // 初始化遥感ADC
    Int_joystick_init();
    while(1)
    {
        App_process_joystick_data();
        vTaskDelayUntil(&xLastWakeTime, JOYSTICK_TASK_PERIOD);
    }
}

void key_task(void *args)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    while(1)
    {
        App_process_key_data();
        vTaskDelayUntil(&xLastWakeTime, KEY_TASK_PERIOD);
    }
}


void com_task(void *args)
{
    //获取当前的基准时间
    TickType_t xLastWakeTime = xTaskGetTickCount();
    while(1)
    {
        //将打包好的数据发送出去
        App_transmit_data();

        // 6ms执行一次
        //算上函数运行时间 总计6ms
        vTaskDelay(COMM_TASK_PERIOD);
    }
}

void oled_task(void *args)
{
    //获取当前的基准时间
    TickType_t xLastWakeTime = xTaskGetTickCount();
    App_display_init();
    while(1)
    {
        
        vTaskDelayUntil(&xLastWakeTime, OLED_TASK_PERIOD);
    }
}
