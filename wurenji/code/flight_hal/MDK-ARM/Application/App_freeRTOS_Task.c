#include "App_freeRTOS_Task.h"

//STM32F103C8T6 SRAM 20K =>分配12K给操作系统
//内存管理 => C语言中的结构体通常保存在堆中   不会自动垃圾回收  =>  始终使用同一个结构体   不断循环使用  

//LED灯结构体
LED_Struct left_top_led = {.port = LED1_GPIO_Port, .pin = LED1_Pin};
LED_Struct right_top_led = {.port = LED2_GPIO_Port, .pin = LED2_Pin};
LED_Struct right_bottom_led = {.port = LED3_GPIO_Port, .pin = LED3_Pin};
LED_Struct left_bottom_led = {.port = LED4_GPIO_Port, .pin = LED4_Pin};

//表示当前连接状态
Remote_State remote_state = REMOTE_CONNECTED;
//表示当前飞行状态
Flight_State flight_State = IDLE;
//扩展获取接收的遥控数据
Remote_Data remote_data = {.thr = 0, .yaw = 500, .pit = 500, .rol = 500, .shutdown = 0, .fix_height = 0};

//按下定高的时候的飞行的高度
uint16_t fix_height = 0;

//电池电压 => 数组保存
uint8_t back_buff[TX_PLOAD_WIDTH] = {0};


//电池管理任务
void power_task(void *args);
//最小推荐128 => 128*4 = 512B
#define POWER_TASK_STACK_SIZE 128
//最低优先级为0，但不推荐使用，因为0给到了系统空闲任务
#define POWER_TASK_PRIORITY 4
TaskHandle_t power_task_handle;
//定义任务的周期
#define POWER_TASK_PERIOD 10000


//飞行控制任务
void flight_task(void *args);
#define FLIGHT_TASK_STACK_SIZE 128
#define FLIGHT_TASK_PRIORITY 3
TaskHandle_t flight_task_handle;
#define FLIGHT_TASK_PERIOD 6

//LED灯任务
void led_task(void *args);
#define LED_TASK_STACK_SIZE 128
#define LED_TASK_PRIORITY 1
TaskHandle_t led_task_handle;
#define LED_TASK_PERIOD 100

//通讯任务
void com_task(void *args);
#define COM_TASK_STACK_SIZE 128
#define COM_TASK_PRIORITY 4
TaskHandle_t com_task_handle;
//任务周期
#define COMM_TASK_PERIOD 10

/**
 * @brief 启动FreeRTOS操作系统
 * 
 * @param pvParameters 
 */
void App_freeRTOS_start(void)
{
    //1.创建电源管理任务
    xTaskCreate(power_task, "power_task", POWER_TASK_STACK_SIZE, NULL, POWER_TASK_PRIORITY, &power_task_handle);
    //2.创建飞行控制任务
    xTaskCreate(flight_task, "flight_task", FLIGHT_TASK_STACK_SIZE, NULL, FLIGHT_TASK_PRIORITY, &flight_task_handle);
    //3.创建LED灯任务
    xTaskCreate(led_task, "led_task", LED_TASK_STACK_SIZE, NULL, LED_TASK_PRIORITY, &led_task_handle);
    //4.创建通讯任务
    xTaskCreate(com_task, "com_task", COM_TASK_STACK_SIZE, NULL, COM_TASK_PRIORITY, &com_task_handle);
    //启动调度器
    vTaskStartScheduler();
}
void power_task(void *args)
{
    //获取当前的基准时间
    TickType_t xLastWakeTime = xTaskGetTickCount();
    while (1)
    {

        //每隔10秒执行一次 => 避免自动关机
        vTaskDelayUntil(&xLastWakeTime, POWER_TASK_PERIOD);
        //启动电源
        //Int_IP5305T_start();

        //使用直接任务通知的接收方式实现10s处理一次
        //一直等任务通知 直到收到通知res=1 or 超时res=0
        uint32_t res = ulTaskNotifyTake(pdTRUE, POWER_TASK_PERIOD);
        if (res != 0)
        {
            //收到通知
            Int_IP5305T_shutdown();
        }
        else
        {
            //不需要关机 => 正常启动
            Int_IP5305T_start();
        }
    }
}

void flight_task(void *args)
{
    //获取当前基准时间
    TickType_t xLastWakeTime = xTaskGetTickCount();
    uint8_t count = 0;
    //先初始化MPU6050
    App_flight_init();
    while (1)
    {
        // 根据MPU6050测量的数据 姿态解算得到欧拉角  
        App_flight_get_euler_angle();

        // 根据当前的欧拉角 进行PID计算控制
        App_flight_pid_process();

        //判断定高
        if(flight_State == FIX_HEIGHT)
        {
            //激光测距仪的数据采集 20ms一次
            count++;
            if(count >= 4)
            {
                App_flight_fix_height_pid_process();
                count = 0;
            }
        }
        else
        {
            flight_State = NORMAL;
        }

        //根据PID计算结果 对电机进行控制
        App_flight_control_motor();

        //打印激光测距仪得到的距离值
        // uint16_t distance = Int_VL53L1X_GetDistance();
        // debug_printf("distance:%d\r\n", distance);

        vTaskDelayUntil(&xLastWakeTime, FLIGHT_TASK_PERIOD);
    }
}

void led_task(void *args)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    uint8_t count = 0;
    while (1)
    {
        count++;
        //前两个灯表示连接状态
        if(remote_state == REMOTE_CONNECTED)
        {
            //点亮前两个灯
            Int_led_turn_on(&left_top_led);
            Int_led_turn_on(&right_top_led);
        }
        else if(remote_state == REMOTE_DISCONNECTED)
        {
            //熄灭前两个灯
            Int_led_turn_off(&left_top_led);
            Int_led_turn_off(&right_top_led);
        }

        //后两个灯表示飞行状态
        if(flight_State == IDLE)
        {
            //后两个灯慢闪 => 500ms闪烁一次
            if(count % 5 == 0){
                Int_led_toggle(&left_bottom_led);
                Int_led_toggle(&right_bottom_led);
            }
        }
        else if(flight_State == NORMAL)
        {
            //后两个灯快闪 => 200ms闪烁一次
            if(count % 2 == 0){
                Int_led_toggle(&left_bottom_led);
                Int_led_toggle(&right_bottom_led);
            }
        }
        else if(flight_State == FIX_HEIGHT)
        {
            //后两个灯常量
            Int_led_turn_on(&left_bottom_led);
            Int_led_turn_on(&right_bottom_led);
        }
        else if(flight_State == FAIL)
        {
            //熄灭后两个灯
            Int_led_turn_off(&left_bottom_led);
            Int_led_turn_off(&right_bottom_led);
        }


        //将count计数重置
        if(count >= 10)
        {
            count = 0;
        }
        
        vTaskDelayUntil(&xLastWakeTime, LED_TASK_PERIOD);
    }
}


void com_task(void *args)
{
    TickType_t xLastWakeTime = xTaskGetTickCount();
    //初始化电池电压测量
    Int_bat_ADC_Init();
    while (1)
    {
        //1.接收数据
        uint8_t ret = App_receive_data();

        //2.根据接收数据的返回值 处理当前飞机的连接状态
        App_process_connect_state(ret);

        //3.处理关机命令
        if (remote_data.shutdown == 1)
        {
            //使用Int_IP5305T_shutdown();关机 功能可以实现 但是项目有结构比较奇怪
            //Int_IP5305T_shutdown();

            //使用直接任务通知 => 通知电源任务 => 执行关机
            xTaskNotifyGive(power_task_handle);
        }
        
        //4.处理飞行状态
        App_process_flight_state();

        //5.准备回传电池电压值
        float voltage = Int_bat_ADC_Read();
        sprintf((char *)back_buff, "%.2f", voltage);
        //debug_printf("voltage:%.2f\r\n", voltage);

        //6ms执行一次 接受数据的时间间隔应该等于发送数据的时间间隔
        vTaskDelay(COMM_TASK_PERIOD);
    }
}
