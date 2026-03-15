# STM32 Soil Moisture Monitor — Bare-Metal C

> A bare-metal embedded C application for the STM32 Nucleo-F303RE that reads a capacitive soil moisture sensor via ADC and drives an alert system using GPIO, UART, and a 7-segment display.

---

## Overview

This project implements a standalone soil moisture monitoring system without any RTOS. The STM32 periodically samples a capacitive moisture sensor, classifies the reading into DRY / OK / WET zones, and:

- Displays the moisture level on a **4-digit 7-segment display** (via SPI shift registers)
- Toggles **LED indicators** per zone (red / green / blue)
- Sends **UART status messages** to a host terminal at 1 Hz
- Triggers an **alert buzzer** when soil is critically dry

```
Capacitive Soil Sensor
         │  Analog (0–3.3V)
         ▼
    STM32 ADC (PA0)
         │  12-bit raw value
         ▼
    Zone Classifier
    ┌────┴───────────────┐
    │ DRY  │  OK  │ WET  │
    └──┬───┴──┬───┴──┬───┘
       │      │      │
    Red LED Green   Blue LED
    + Buzzer  LED
         │
    UART → Terminal
    SPI  → 7-Seg Display
```

---

## Hardware

| Component | Pin / Interface |
|-----------|----------------|
| Soil sensor (capacitive) | PA0 (ADC1_IN1) |
| Red LED (DRY) | PB0 |
| Green LED (OK) | PB1 |
| Blue LED (WET) | PB2 |
| Buzzer (active) | PC0 |
| 7-Segment (SPI) | SPI1 (PA5/PA7) + PA4 (CS) |
| UART status | USART2 (PA2/PA3) — 9600 baud |
| Board | STM32 Nucleo-F303RE |

---

## Moisture Zones

| Zone | ADC Range (12-bit) | Meaning |
|------|-------------------|---------|
| DRY  | 0 – 1365 | Soil needs water |
| OK   | 1366 – 2730 | Healthy moisture |
| WET  | 2731 – 4095 | Over-watered |

---

## Build

Open in **STM32CubeIDE** (v1.13+). The `.ioc` file configures:
- ADC1 in single-conversion mode, software trigger
- TIM6 for 1 Hz periodic interrupt
- USART2 at 9600 baud
- SPI1 for display
- GPIO outputs for LEDs and buzzer

```bash
# Or build with arm-none-eabi-gcc directly:
arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -O2 \
    Core/Src/*.c -ICore/Inc \
    -T STM32F303RETX_FLASH.ld -o soil_monitor.elf
```

---

## Directory Structure

```
stm32_soil_moisture/
├── Core/
│   ├── Inc/
│   │   ├── soil_sensor.h       # ADC + zone classification
│   │   ├── display_spi.h       # 7-segment SPI driver
│   │   └── alert.h             # LED + buzzer control
│   └── Src/
│       ├── soil_sensor.c
│       ├── display_spi.c
│       ├── alert.c
│       └── main.c
├── Drivers/                    # STM32 HAL (CubeMX generated)
├── config/
│   └── thresholds.h            # Moisture zone ADC thresholds
└── README.md
```

---

## UART Output (9600 baud)

```
[SOIL] ADC=1842  Zone=OK    Moisture=45%
[SOIL] ADC=0934  Zone=DRY   Moisture=23%  *** ALERT ***
[SOIL] ADC=3102  Zone=WET   Moisture=76%
```

---

## Author

Madhav — Embedded Systems / Robotics & Mechatronics, Monash University
