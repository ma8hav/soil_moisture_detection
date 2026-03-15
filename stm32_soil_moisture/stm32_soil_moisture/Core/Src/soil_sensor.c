#include "soil_sensor.h"
#include <stdio.h>

SoilReading soil_sensor_read(ADC_HandleTypeDef *hadc)
{
    SoilReading r;

    HAL_ADC_Start(hadc);
    HAL_ADC_PollForConversion(hadc, HAL_MAX_DELAY);
    r.adc_raw     = (uint16_t)HAL_ADC_GetValue(hadc);
    HAL_ADC_Stop(hadc);

    r.moisture_pct = soil_adc_to_pct(r.adc_raw);
    r.zone         = soil_classify(r.adc_raw);

    return r;
}

uint8_t soil_adc_to_pct(uint16_t adc_raw)
{
    /* Capacitive sensors: higher ADC = wetter */
    uint32_t pct = ((uint32_t)adc_raw * 100u) / 4095u;
    if (pct > 100u) pct = 100u;
    return (uint8_t)pct;
}

MoistureZone soil_classify(uint16_t adc_raw)
{
    if (adc_raw <= SOIL_ADC_DRY_MAX) return ZONE_DRY;
    if (adc_raw <= SOIL_ADC_OK_MAX)  return ZONE_OK;
    return ZONE_WET;
}

void soil_format_uart(const SoilReading *r, char *buf, uint16_t buf_len)
{
    static const char *zone_names[] = {"DRY", "OK ", "WET"};
    const char *alert = (r->adc_raw < SOIL_ADC_ALERT_THRESHOLD) ? "  *** ALERT ***" : "";

    snprintf(buf, buf_len,
             "[SOIL] ADC=%04u  Zone=%s  Moisture=%3u%%%s\r\n",
             r->adc_raw,
             zone_names[r->zone],
             r->moisture_pct,
             alert);
}
