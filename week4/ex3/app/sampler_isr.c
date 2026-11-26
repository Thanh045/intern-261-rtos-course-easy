
/* Week 4 / Ex2 - TIM2 periodic sampling IRQ, 400 Hz. */
#include "FreeRTOS.h"
#include "queue.h"
#include "main.h"
#include "params.h"
#include "datalogger_types.h"
#include "sampler_isr.h"

QueueHandle_t sample_queue = NULL;

volatile uint32_t so_mau_bi_mat = 0;

static TIM_HandleTypeDef htim2_sampler;

void sampler_isr_init(void)
{
    // Cap dung tan so cho TIM2, khi he so cua APB1 khac 1
    uint32_t pclk1 = HAL_RCC_GetPCLK1Freq();
    uint32_t tim_clk = pclk1;

    uint32_t apb1_presc =
        (RCC->CFGR & RCC_CFGR_PPRE1);

    if (apb1_presc != RCC_HCLK_DIV1) {
        tim_clk *= 2U;
    }

    configASSERT(sample_queue != NULL);
    configASSERT((tim_clk % 1000000U) == 0U);

    // Dam bao phep chia tan so la chia het,
    // giup chu ky lay mau chinh xac
    configASSERT((1000000U % SAMPLE_RATE_HZ) == 0U);

    __HAL_RCC_TIM2_CLK_ENABLE();

    htim2_sampler.Instance = TIM2;

    htim2_sampler.Init.Prescaler =
        (tim_clk / 1000000U) - 1U;

    htim2_sampler.Init.CounterMode =
        TIM_COUNTERMODE_UP;

    htim2_sampler.Init.Period =
        (1000000U / SAMPLE_RATE_HZ) - 1U;

    htim2_sampler.Init.ClockDivision =
        TIM_CLOCKDIVISION_DIV1;

    htim2_sampler.Init.AutoReloadPreload =
        TIM_AUTORELOAD_PRELOAD_DISABLE;

    HAL_StatusTypeDef ok_init =
        HAL_TIM_Base_Init(&htim2_sampler);

    configASSERT(ok_init == HAL_OK);

    HAL_NVIC_SetPriority(TIM2_IRQn, 6, 0);
    HAL_NVIC_EnableIRQ(TIM2_IRQn);

    HAL_StatusTypeDef ok_start =
        HAL_TIM_Base_Start_IT(&htim2_sampler);

    configASSERT(ok_start == HAL_OK);
}

// Kiem tra kep bang flag va source
// xem co dung ngat do tran bo dem
void TIM2_IRQHandler(void)
{
    if ((__HAL_TIM_GET_FLAG(
            &htim2_sampler, TIM_FLAG_UPDATE) != RESET) && // Doc bit 0 thanh ghi SR (thanh ghi trang thai)
        (__HAL_TIM_GET_IT_SOURCE(
            &htim2_sampler, TIM_IT_UPDATE) != RESET)) { // Doc thanh ghi cho phep ngat

        __HAL_TIM_CLEAR_IT(
            &htim2_sampler, TIM_IT_UPDATE
        );

        sampler_timer_callback();
    }
}

void sampler_timer_callback(void)
{
    // Bat dau do latency: PA0 = HIGH
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_SET);

    sensor_sample_t s = {0};
    BaseType_t task_woken = pdFALSE;

    s.timestamp = DWT->CYCCNT;

    BaseType_t ket_qua = xQueueSendFromISR(
        sample_queue,
        &s,
        &task_woken
    );

    if (ket_qua != pdPASS) {
        so_mau_bi_mat++;
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_RESET);
    }

    portYIELD_FROM_ISR(task_woken);
}