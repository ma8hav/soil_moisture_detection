#ifndef ALERT_H
#define ALERT_H

#include "stm32f3xx_hal.h"
#include "soil_sensor.h"

/* GPIO pin definitions — match CubeMX configuration */
#define LED_DRY_PORT   GPIOB
#define LED_DRY_PIN    GPIO_PIN_0

#define LED_OK_PORT    GPIOB
#define LED_OK_PIN     GPIO_PIN_1

#define LED_WET_PORT   GPIOB
#define LED_WET_PIN    GPIO_PIN_2

#define BUZZER_PORT    GPIOC
#define BUZZER_PIN     GPIO_PIN_0

/**
 * @brief Update LED and buzzer outputs based on current zone.
 */
void alert_update(MoistureZone zone, uint16_t adc_raw);

/**
 * @brief Turn all LEDs and buzzer off.
 */
void alert_clear_all(void);

#endif /* ALERT_H */
