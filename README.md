# Embedded Data Acquisition and Monitoring System

## Overview
A voltage monitoring system developed using the **PIC18F4580** microcontroller. It uses a potentiometer as an analog input to simulate a sensor and monitors voltage levels using the ADC peripheral.

## Features
- Reads analog voltage using the 10-bit ADC.
- Uses Timer1 interrupts for periodic sampling.
- Converts ADC readings into voltage values.
- Identifies normal, warning and critical voltage conditions using predefined thresholds.
- Displays voltage status on a 16×2 LCD.
- Transmits voltage readings and status through UART.

## Hardware and Software
- **Microcontroller:** PIC18F4580
- **Programming Language:** Embedded C
- **IDE:** MPLAB X IDE
- **Compiler:** XC8
- **Simulation:** PICSimLab
- **Input:** Potentiometer
- **Display:** 16×2 LCD
- **Communication:** UART

## Working Principle
1. The potentiometer provides a variable analog voltage to the ADC input.
2. The ADC converts the analog voltage into a 10-bit digital value.
3. Timer1 generates periodic interrupts to control the sampling interval.
4. The digital value is converted into its corresponding voltage.
5. The voltage is compared against predefined warning and critical thresholds.
6. The voltage reading and corresponding status are displayed on the LCD and transmitted to a PC through UART.

## Voltage Thresholds
| Condition | Voltage |
|---|---|
| Normal | Below 3.5 V |
| Warning | 3.5 V to below 4.5 V |
| Critical | 4.5 V and above |

## Learning Outcomes
- ADC configuration and analog voltage measurement.
- Timer1 configuration and interrupt handling.
- LCD interfacing in 4-bit mode.
- UART configuration and serial communication.
- Working with PIC18F4580 registers and peripherals.

## Note
The project was developed and tested using PICSimLab simulation. A potentiometer is used to simulate an analog sensor input.
