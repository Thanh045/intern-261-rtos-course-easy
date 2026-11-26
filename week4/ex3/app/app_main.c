
/* Week 4 / Ex3 - Data Logger + Measurement */

#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "main.h"
#include "params.h"
#include "mpu6050.h"
#include "sampler_isr.h"
#include "logger_task.h"
#include "measure_task.h"

#define PROC_TASK_STACK_WORDS    512U
#define UART_TASK_STACK_WORDS    512U
#define MEASURE_TASK_STACK_WORDS 512U
#define NOISE_TASK_STACK_WORDS   256U

#define PROC_TASK_PRIORITY      3U
#define UART_TASK_PRIORITY      2U
#define MEASURE_TASK_PRIORITY   1U
#define NOISE_TASK_PRIORITY     3U

// 0 = do binh thuong, 1 = bat task nhieu
#define BAT_NOISE_TASK 0

volatile uint32_t so_mau_mat_o_task = 0;

// Task xu ly du lieu MPU6050
static void processing_task(void *argument)
{
    sensor_sample_t mau;
    uint32_t timestamp_isr;

    (void)argument;

    // Bat TIM2 khi scheduler da chay
    sampler_isr_init();

    for (;;) {

        // Cho ISR gui timestamp vao sample_queue
        if (xQueueReceive(
                sample_queue,
                &mau,
                portMAX_DELAY
            ) == pdTRUE) {

            // Luu timestamp tu ISR
            timestamp_isr = mau.timestamp;

            // Doc du lieu MPU6050 qua I2C trong task
            mpu6050_read_sample(&mau);

            // Khoi phuc timestamp cua ISR
            mau.timestamp = timestamp_isr;

            // Gui du lieu sang queue cua UART Task
            if (xQueueSend(
                    processed_queue,
                    &mau,
                    0
                ) != pdPASS) {

                so_mau_mat_o_task++;
            }
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_RESET);
        }
    }
}

void app_main(void)
{
    // Khoi tao MPU6050 va DWT
    mpu6050_init();

    // Queue chua timestamp do ISR gui
    sample_queue = xQueueCreate(
        32U, sizeof(sensor_sample_t)
    );

    // Queue chua mau da doc tu MPU6050
    processed_queue = xQueueCreate(
        32U, sizeof(sensor_sample_t)
    );

    configASSERT(sample_queue != NULL);
    configASSERT(processed_queue != NULL);

    // Task xu ly, uu tien cao nhat
    BaseType_t ok_proc = xTaskCreate(
        processing_task,
        "process",
        PROC_TASK_STACK_WORDS,
        NULL,
        PROC_TASK_PRIORITY,
        NULL
    );

    // Task gom 16 mau va gui UART
    BaseType_t ok_uart = xTaskCreate(
        logger_task,
        "uart_log",
        UART_TASK_STACK_WORDS,
        NULL,
        UART_TASK_PRIORITY,
        NULL
    );

    // Task do CPU% va Stack HWM
    BaseType_t ok_measure = xTaskCreate(
        measure_task,
        "measure",
        MEASURE_TASK_STACK_WORDS,
        NULL,
        MEASURE_TASK_PRIORITY,
        NULL
    );

    configASSERT(ok_proc == pdPASS);
    configASSERT(ok_uart == pdPASS);
    configASSERT(ok_measure == pdPASS);

#if BAT_NOISE_TASK == 1

    // Task nhieu cung priority voi Processing Task
    BaseType_t ok_noise = xTaskCreate(
        noise_task,
        "noise",
        NOISE_TASK_STACK_WORDS,
        NULL,
        NOISE_TASK_PRIORITY,
        NULL
    );

    configASSERT(ok_noise == pdPASS);

#endif

    // Khoi dong FreeRTOS
    vTaskStartScheduler();

    for (;;) {
    }
}
