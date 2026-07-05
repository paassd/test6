#include "Com_tool.h"

/**
 * @brief 限制函数
 * 
 * @param value 
 * @param min 
 * @param max 
 * @return int16_t 
 */
int16_t Com_limit(int16_t value, int16_t min, int16_t max)
{
    int16_t result = value;
    if(result < min)
    {
        result = min;
    }
    else if(result > max)
    {
        result = max;
    }
    return result;
}
