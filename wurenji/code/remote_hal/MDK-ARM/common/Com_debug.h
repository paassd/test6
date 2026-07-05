#ifndef __COM_DEBUG_H__
#define __COM_DEBUG_H__

#include "usart.h"
#include "stdio.h"
#include "stdarg.h"

//日志输出打印非常占用cpu资源 打印10字节大概需要1ms 因此在发布版本中关闭日志输出
#define DEBUG_LOG_ENABLE 1

#define __FILE_NAME__ (strrchr(__FILE__, '\\') ? (strrchr(__FILE__, '\\') + 1):__FILE__)
#define __FILE_NAME (strrchr(__FILE_NAME__, '/') ? (strrchr(__FILE_NAME__, '/') + 1):__FILE_NAME__)

#ifdef DEBUG_LOG_ENABLE
//实现打印日志之前，先添加文件名和行号
#define debug_printf(format,...) printf("[%s:%d]" format,__FILE__,__LINE__,##__VA_ARGS__)

#else
#define debug_printf(format,...)

#endif
#endif 
