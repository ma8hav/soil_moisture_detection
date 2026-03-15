#ifndef SOIL_SENSOR_H
#define SOIL_SENSOR_H

#include "stm32f3xx_hal.h"
#include "config/thresholds.h"
#include <stdint.h>

typedef enum {
    ZONE_DRY = 0,
    ZONE_OK  = 1,
    ZONE_WET = 2
} MoistureZone;

typedef struct {
    uint16_t     adc_raw;       /* 12-bit ADC reading (0–4095) */
    uint8_t      moisture_pct;  /* Converted percentage (0–100%) */
    MoistureZone zone;
} SoilReading;

/**
 * @brief Trigger a single ADC conversion and return a populated SoilReading.
 * @param hadc  Pointer to ADC handle (configured in CubeMX).
 */
SoilReading soil_sensor_read(ADC_HandleTypeDef *hadc);

/**
 * @brief Convert a raw 12-bit ADC value to a moisture percentage.
 *        Inverted: lower ADC = drier (capacitive sensor behaviour).
 */
uint8_t soil_adc_to_pct(uint16_t adc_raw);

/**
 * @brief Classify a raw ADC value into DRY / OK / WET zones.
 */
MoistureZone soil_classify(uint16_t adc_raw);

/**
 * @brief Format a UART status string into buf (null-terminated).
 *        buf must be at least 64 bytes.
 */
void soil_format_uart(const SoilReading *r, char *buf, uint16_t buf_len);

#endif /* SOIL_SENSOR_H */
