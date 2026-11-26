
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "main.h"
#include "params.h"
#include "mpu6050.h"
#include "sampler_isr.h"
#include "logger_task.h"

#define PROC_TASK_STACK_WORDS  512U
#define UART_TASK_STACK_WORDS  512U
#define PROC_TASK_PRIORITY     3U
#define UART_TASK_PRIORITY     2U

volatile uint32_t so_mau_mat_o_task = 0;

static void processing_task(void *argument)
{
    sensor_sample_t mau;
    uint32_t timestamp_isr;

    (void)argument;

    // Khoi dong TIM2 khi scheduler da chay
    sampler_isr_init();

    for (;;) {
        if (xQueueReceive(
                sample_queue,
                &mau,
                portMAX_DELAY
            ) == pdTRUE) { // copy du lieu tu sample queue vao dia chi mau, doi vo han neu khong co qeuee, pdTRUE check xem da ghi du vao mau chua

            timestamp_isr = mau.timestamp;

            // Doc MPU6050 trong task, khong phai ISR
            mpu6050_read_sample(&mau);

            // Giu timestamp tai thoi diem ISR
            mau.timestamp = timestamp_isr;

            // Gui mau sang task UART
            if (xQueueSend(
                    processed_queue,
                    &mau,
                    0 // 0 la 0 doi, neu queue khong co mau se tra ve error 
                ) != pdPASS) {

                so_mau_mat_o_task++;
            }
        }
    }
}

void app_main(void)
{
    mpu6050_init();

    sample_queue = xQueueCreate(
        32U, sizeof(sensor_sample_t)
    );

    processed_queue = xQueueCreate(
        32U, sizeof(sensor_sample_t)
    );

    configASSERT(sample_queue != NULL);
    configASSERT(processed_queue != NULL);

    BaseType_t ok_proc = xTaskCreate(
        processing_task,
        "process",
        PROC_TASK_STACK_WORDS,
        NULL,
        PROC_TASK_PRIORITY,
        NULL
    );

    BaseType_t ok_uart = xTaskCreate(
        logger_task,
        "uart_log",
        UART_TASK_STACK_WORDS,
        NULL,
        UART_TASK_PRIORITY,
        NULL
    );

    configASSERT(ok_proc == pdPASS);
    configASSERT(ok_uart == pdPASS);

    vTaskStartScheduler();

    for (;;) {
    }
}
