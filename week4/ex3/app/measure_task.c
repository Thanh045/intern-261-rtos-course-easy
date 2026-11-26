
/* Week 4 / Ex3 - CPU%, Stack HWM va Noise Task */

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "params.h"
#include "measure_task.h"

extern UART_HandleTypeDef huart1;

// Chu ky in thong ke: 2000 ms
#define STATS_WINDOW_MS 2000U

// 0 = khong tao tai lien tuc, 1 = busy-loop lien tuc
#define NOISE_CONTINUOUS 0

// Bien theo doi so vong chay cua Noise Task
volatile uint32_t so_vong_nhieu = 0;

// TODO 1: Bat bo dem DWT CYCCNT
void measure_timer_init(void)
{
    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;

    DWT->CYCCNT = 0;

    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

// TODO 2: Lay gia tri bo dem chu ky CPU
uint32_t measure_timer_value(void)
{
    return DWT->CYCCNT;
}

// Ham gui chuoi thong ke qua UART
static void gui_uart(const char *noi_dung)
{
    HAL_UART_Transmit(
        &huart1,
        (uint8_t *)noi_dung,
        (uint16_t)strlen(noi_dung),
        300U
    );
}

// Task do CPU va Stack HWM
void measure_task(void *argument)
{
    (void)argument;

    static char bang_cpu[768]; // static de luu vao vung nho toan cuc .bss thay vi stack cuc bo cua task
    static TaskStatus_t danh_sach[12];

    char dong[128];

    for (;;) {

        // Cho 2000 ms roi moi thong ke
        vTaskDelay(pdMS_TO_TICKS(STATS_WINDOW_MS));

        // TODO 3: Lay bang CPU% cua cac task
        memset(bang_cpu, 0, sizeof(bang_cpu));

        vTaskGetRunTimeStats(bang_cpu);

        gui_uart("\r\n=== CPU STATS ===\r\n");
        gui_uart(bang_cpu);

        // TODO 4: Lay danh sach cac task
        UBaseType_t so_task = uxTaskGetSystemState(
            danh_sach,
            12,
            NULL
        );

        gui_uart("\r\n=== STACK HWM ===\r\n");

        for (UBaseType_t i = 0; i < so_task; i++) {

            // HWM tra ve so word con trong
            UBaseType_t hwm_word =
                uxTaskGetStackHighWaterMark(
                    danh_sach[i].xHandle
                );

            // Doi word sang bytes
            uint32_t hwm_bytes =
                (uint32_t)hwm_word * sizeof(StackType_t);

            snprintf(
                dong,
                sizeof(dong),
                "%s: %lu bytes\r\n",
                danh_sach[i].pcTaskName,
                (unsigned long)hwm_bytes
            );

            gui_uart(dong);
        }
    }
}

// TODO 5: Tao task nhieu de kiem tra tai CPU
void noise_task(void *argument)
{
    (void)argument;

    for (;;) {

        // Busy-loop chiem CPU
        for (volatile uint32_t i = 0;
             i < 20000U;
             i++) {
            __NOP();
        }

        so_vong_nhieu++;

#if NOISE_CONTINUOUS == 0
        // Nhuong CPU de Logger va Measure van chay
        vTaskDelay(1);
#endif
    }
}
