
#ifndef LOGGER_TASK_H
#define LOGGER_TASK_H

#include "FreeRTOS.h"
#include "queue.h"

extern QueueHandle_t processed_queue;

/* Task nhan mau da xu ly tu processed_queue,
 * gom 16 mau va gui qua UART.
 */
void logger_task(void *argument);

#endif /* LOGGER_TASK_H */
