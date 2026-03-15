#ifndef THRESHOLDS_H
#define THRESHOLDS_H

/* ── Moisture zone ADC thresholds (12-bit, 0–4095) ────────────────────────
 * Calibrate these values for your specific capacitive sensor and soil type.
 * Dry soil → lower capacitance → lower ADC reading.
 * Wet soil → higher capacitance → higher ADC reading.
 * ----------------------------------------------------------------------- */
#define SOIL_ADC_DRY_MAX   1365u   /* 0    – 1365 → DRY  */
#define SOIL_ADC_OK_MAX    2730u   /* 1366 – 2730 → OK   */
                                   /* 2731 – 4095 → WET  */

/* Alert: buzz if below this value (critically dry) */
#define SOIL_ADC_ALERT_THRESHOLD  800u

/* Sampling period (ms) — set TIM6 period to match */
#define SOIL_SAMPLE_PERIOD_MS  1000u

#endif /* THRESHOLDS_H */
