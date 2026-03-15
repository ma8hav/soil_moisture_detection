/**
 * main.c — STM32 Soil Moisture Monitor
 *
 * Peripheral initialisation is handled by STM32CubeMX-generated code.
 * This file contains only application logic.
 */

#include "main.h"
#include "soil_sensor.h"
#include "alert.h"
#include <string.h>

/* ── CubeMX-generated handles ───────────────────────────────────────────── */
extern ADC_HandleTypeDef  hadc1;
extern UART_HandleTypeDef huart2;
extern TIM_HandleTypeDef  htim6;

/* ── Application state ───────────────────────────────────────────────────── */
static volatile uint8_t sample_flag = 0;  /* set by TIM6 ISR every 1 s */
static char uart_buf[64];

/* ── TIM6 period-elapsed callback (1 Hz) ────────────────────────────────── */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM6)
        sample_flag = 1;
}

/* ── Application entry point ─────────────────────────────────────────────── */
void app_run(void)
{
    HAL_TIM_Base_Start_IT(&htim6);   /* start 1 Hz timer */
    alert_clear_all();

    while (1) {
        if (sample_flag) {
            sample_flag = 0;

            SoilReading reading = soil_sensor_read(&hadc1);
            alert_update(reading.zone, reading.adc_raw);

            soil_format_uart(&reading, uart_buf, sizeof(uart_buf));
            HAL_UART_Transmit(&huart2,
                              (uint8_t *)uart_buf,
                              (uint16_t)strlen(uart_buf),
                              HAL_MAX_DELAY);
        }

        /* Low-power sleep between samples */
        HAL_PWR_EnterSLEEPMode(PWR_MAINREGULATOR_ON, PWR_SLEEPENTRY_WFI);
    }
}
