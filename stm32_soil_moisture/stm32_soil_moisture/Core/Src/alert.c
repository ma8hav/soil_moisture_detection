#include "alert.h"
#include "config/thresholds.h"

void alert_clear_all(void)
{
    HAL_GPIO_WritePin(LED_DRY_PORT, LED_DRY_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED_OK_PORT,  LED_OK_PIN,  GPIO_PIN_RESET);
    HAL_GPIO_WritePin(LED_WET_PORT, LED_WET_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(BUZZER_PORT,  BUZZER_PIN,  GPIO_PIN_RESET);
}

void alert_update(MoistureZone zone, uint16_t adc_raw)
{
    alert_clear_all();

    switch (zone) {
        case ZONE_DRY:
            HAL_GPIO_WritePin(LED_DRY_PORT, LED_DRY_PIN, GPIO_PIN_SET);
            /* Buzz if critically dry */
            if (adc_raw < SOIL_ADC_ALERT_THRESHOLD)
                HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_SET);
            break;

        case ZONE_OK:
            HAL_GPIO_WritePin(LED_OK_PORT, LED_OK_PIN, GPIO_PIN_SET);
            break;

        case ZONE_WET:
            HAL_GPIO_WritePin(LED_WET_PORT, LED_WET_PIN, GPIO_PIN_SET);
            break;

        default:
            break;
    }
}
