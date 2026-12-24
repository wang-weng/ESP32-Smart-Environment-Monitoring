# ESP32 Smart Environment Monitoring System

## Project Overview

This project is an ESP32-based environmental monitoring system simulated using Wokwi. It uses a DHT22 sensor to measure temperature and humidity and displays the readings through an LCD 1602 I2C display.

An LED indicator automatically activates when the temperature reaches or exceeds 30°C, providing a simple high-temperature warning.

## Components Used

- ESP32 Development Board
- DHT22 Temperature and Humidity Sensor
- LCD 1602 I2C Display
- Red LED
- 220Ω Resistor
- Jumper Wires
- Wokwi Simulator

## Features

- Real-time temperature monitoring
- Real-time humidity monitoring
- LCD data display
- Automatic temperature warning
- LED status indicator
- Serial Monitor output
- Basic sensor error handling

## Pin Configuration

| Component | ESP32 Pin |
|---|---|
| DHT22 Data | GPIO 15 |
| LCD SDA | GPIO 21 |
| LCD SCL | GPIO 22 |
| LED | GPIO 2 |

## System Operation

The system continuously reads temperature and humidity from the DHT22 sensor.

- **Below 30°C:** LED remains OFF (Normal Condition).
- **30°C or higher:** LED turns ON (High Temperature Warning).

## Testing Results

The system was tested under two conditions:

| Temperature | LED Status | Result |
|---|---|---|
| 24°C | OFF | Normal |
| 35.2°C | ON | Warning |

Both tests produced the expected results.

## Software and Libraries

- Arduino C++
- Wokwi Simulator
- Adafruit DHT Sensor Library
- Adafruit Unified Sensor
- LiquidCrystal I2C

## Project Status

Successfully simulated and tested using Wokwi.

## Developer

Computer Engineering Student  
Beginner Embedded Systems and IoT Developer

## Project Screenshots

### 1. Circuit Overview
Shows the ESP32, DHT22 sensor, LCD display, LED, and circuit connections.

![Circuit Overview](Images/circuit-overview.png)

### 2. Normal Operation
Temperature: 24°C | Humidity: 40% | LED: OFF

![Normal Operation](Images/normal-operation.png)

### 3. High-Temperature Warning
Temperature: 35°C | LED: ON | Warning activated.

![High Temperature Warning](Images/high-temperature-warning.png)

## Live Simulation

You can view and interact with the project using Wokwi:

[Open ESP32 Smart Environment Monitoring System](https://wokwi.com/projects/484260401715451905)
