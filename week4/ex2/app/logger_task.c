
/* Week 4 / Ex2 - UART logger task. */
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "main.h"
#include "params.h"
#include "datalogger_types.h"
#include "logger_task.h"
volatile uint32_t so_khoi_moi_giay = 0;
volatile uint32_t thoi_gian_uart_us = 0;
extern UART_HandleTypeDef huart1;

QueueHandle_t processed_queue = NULL;

volatile uint32_t so_khoi_gui_loi = 0;
volatile uint32_t queue_processed_max = 0;

static sensor_sample_t block[LOG_BLOCK_SAMPLES];


void logger_task(void *argument)
{
    uint32_t filled = 0;

    // Dem so khoi UART gui thanh cong trong 1 giay
    uint32_t dem_khoi = 0;

    TickType_t moc_thoi_gian = xTaskGetTickCount();

    (void)argument;

    configASSERT(
        huart1.Init.BaudRate == UART_BAUD
    );

    for (;;) {

        // Cho va lay 1 mau tu processed_queue
        if (xQueueReceive(
                processed_queue,
                &block[filled],
                portMAX_DELAY
            ) == pdTRUE) { // pdTRUE: nhan mau thanh cong

            // Dem so phan tu con trong queue sau khi rut
            UBaseType_t waiting =
                uxQueueMessagesWaiting(processed_queue);

            // Luu so phan tu cho lon nhat da quan sat
            if ((uint32_t)waiting > queue_processed_max) {
                queue_processed_max = (uint32_t)waiting;
            }

            // Da nhan them 1 mau vao block
            filled++;

            // Khi du 16 mau thi gui 1 khoi qua UART
            if (filled == LOG_BLOCK_SAMPLES) {

                // Ghi thoi diem truoc khi bat dau gui UART
                uint32_t bat_dau = DWT->CYCCNT;

                HAL_StatusTypeDef status =
                    HAL_UART_Transmit(
                        &huart1,
                        (uint8_t *)block,
                        (uint16_t)sizeof(block),
                        100U
                    );

                // Ghi thoi diem sau khi gui UART xong
                uint32_t ket_thuc = DWT->CYCCNT;

                // Tinh thoi gian gui theo micro giay
                // STM32 chay 72 MHz = 72 chu ky/us
                thoi_gian_uart_us =
                    (ket_thuc - bat_dau) / 72U;

                // Neu gui that bai thi tang bo dem loi
                if (status != HAL_OK) {
                    so_khoi_gui_loi++;
                } else {
                    // Gui thanh cong thi dem them 1 khoi
                    dem_khoi++;
                }

                // Xoa so mau da gom de bat dau khoi moi
                filled = 0;
            }

            // Kiem tra da qua 1000 ms hay chua
            TickType_t hien_tai = xTaskGetTickCount();

            if ((hien_tai - moc_thoi_gian)
                >= pdMS_TO_TICKS(1000)) {

                // Luu so khoi gui trong cua so do vua qua
                so_khoi_moi_giay = dem_khoi;

                // Reset bo dem cho cua so do tiep theo
                dem_khoi = 0;

                // Bat dau cua so do moi
                moc_thoi_gian = hien_tai;
            }
        }
    }
}
