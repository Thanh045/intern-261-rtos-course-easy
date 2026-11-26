#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

#include "stm32f1xx.h"
#include "params.h"
// Khai bao ham do thoi gian CPU
void measure_timer_init(void);
uint32_t measure_timer_value(void);
#define configCPU_CLOCK_HZ                      SystemCoreClock
#define configTICK_RATE_HZ                      1000
#define configUSE_PREEMPTION                    1
#define configUSE_TIME_SLICING                  1
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 0
#define configMAX_PRIORITIES                    5
#define configUSE_16_BIT_TICKS                  0
#define configIDLE_SHOULD_YIELD                 1
#define configUSE_MUTEXES                       1
#define configMINIMAL_STACK_SIZE               128
#define configTOTAL_HEAP_SIZE                  11264
#define configSUPPORT_DYNAMIC_ALLOCATION       1
#define configSUPPORT_STATIC_ALLOCATION        1
#define configMAX_TASK_NAME_LEN                16

#define configCHECK_FOR_STACK_OVERFLOW         2
#define configUSE_MALLOC_FAILED_HOOK           1
#define configUSE_TASK_NOTIFICATIONS           1
#define configUSE_IDLE_HOOK                    0
#define configUSE_TICK_HOOK                    0
#define configUSE_CO_ROUTINES                  0
#define configGENERATE_RUN_TIME_STATS           1 // bật thống kê thời gian
#define configUSE_TRACE_FACILITY                1 // lưu thông tin chi tiết của các task để thống kê
#define configUSE_STATS_FORMATTING_FUNCTIONS    1 // cho dô một định dạng bảng cố định để in

#define portCONFIGURE_TIMER_FOR_RUN_TIME_STATS() measure_timer_init()
#define portGET_RUN_TIME_COUNTER_VALUE()        measure_timer_value()
#define configUSE_TIMERS                       0
#define configTIMER_TASK_PRIORITY              2
#define configTIMER_QUEUE_LENGTH               5
#define configTIMER_TASK_STACK_DEPTH           128
#define INCLUDE_vTaskSuspend              1
#define INCLUDE_xTaskGetCurrentTaskHandle  1
#define INCLUDE_vTaskDelay                     1
#define INCLUDE_xTaskDelayUntil                1
#define INCLUDE_uxTaskGetStackHighWaterMark     1
#define INCLUDE_xTaskGetIdleTaskHandle         1
#define INCLUDE_xTimerGetTimerDaemonTaskHandle 1
#define INCLUDE_uxTaskPriorityGet                1 
#define configPRIO_BITS                        __NVIC_PRIO_BITS
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY 15
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY 5

#define configKERNEL_INTERRUPT_PRIORITY \
    (configLIBRARY_LOWEST_INTERRUPT_PRIORITY << (8 - configPRIO_BITS))

#define configMAX_SYSCALL_INTERRUPT_PRIORITY \
    (configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << (8 - configPRIO_BITS))

#ifndef __ASSEMBLER__ // chỉ đưa khai báo hàm C vào khi không biên dịch dưới dạng Assembly.
void dung_khi_assert(const char *tep, int dong); // báo cho trình biên dịch hàm này, tep : tên file, dong: số dòng
#endif

#define configASSERT(x)                         \
    do {                                        \
        if ((x) == 0) {                         \
            dung_khi_assert(__FILE__, __LINE__);\
        }                                       \
    } while (0) // điều kiện lặp luôn sai
#define vPortSVCHandler     SVC_Handler
#define xPortPendSVHandler  PendSV_Handler
#define xPortSysTickHandler SysTick_Handler

#endif