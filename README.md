# REPS Task Firmware

## Overview

**REPS_Task_Firmware** is an ESP32-based embedded firmware project designed to integrate multiple communication and display technologies. It reads CAN bus data from IVT sensors and displays real-time information on a HUB75 LED matrix panel.

## Key Features

- **CAN Communication**: TWAI driver at 500 kbps for vehicle/system data exchange
- **Sensor Integration**: IVT sensor interfacing for real-time data acquisition
- **LED Matrix Display**: HUB75 protocol support for displaying data on RGB LED panels via DMA-based rendering
- **Serial Monitoring**: 115200 baud debug interface for development and diagnostics

## Hardware

- **Microcontroller**: ESP-WROVER-Kit (ESP32)
- **Display**: HUB75 LED Matrix Panel
- **Communication**: CAN Bus (TWAI)
- **Sensor**: IVT-Sensor

## Technology Stack

- **Framework**: Arduino (PlatformIO)
- **Build System**: PlatformIO
- **Libraries**:
  - ESP32 HUB75 LED MATRIX PANEL DMA Display
  - Adafruit GFX Library


