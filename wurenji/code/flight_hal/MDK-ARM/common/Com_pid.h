#ifndef COM_PID_H
#define COM_PID_H

#include "main.h"

#define PID_PERIOD 0.006

// PID结构体  如果CPU性能够强 推荐使用double
// kp,ki,kd需要在初始化时确定 目标值和测量值需要在计算时传递
typedef struct
{
    float kp;            // 比例部分 值越大响应速度越快 
    float ki;            // 积分部分 解决稳态误差 无人机控制中 积分项一般不使用
    float kd;            // 微分部分 值越大抑制效果越好 解决过调震荡
    float err;           // 误差值
    float desire;        // 目标值
    float measure;       // 测量值
    float last_err;      // 上一次误差值
    float integral;      // 积分累计
    float output;        // 输出值
} PID_Struct;

// 单次PID计算
void Com_PID_Calc(PID_Struct *pid);

//串级PID计算
void Com_PID_Calc_Chain(PID_Struct *out_pid, PID_Struct *in_pid);

/**
 * @brief 限制电机数值在正常范围内
 * 
 * @param speed 输入速度
 * @param max_speed 最大速度
 * @param min_speed 最小速度
 * @return int16_t 输出速度
 */
int16_t Com_limit(int16_t speed, int16_t max_speed, int16_t min_speed);

#endif // COM_PID_H
