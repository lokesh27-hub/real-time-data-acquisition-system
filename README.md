# Real-Time Data Acquisition System

An embedded sensor monitoring system built on the **LPC2129 (ARM7)** and written in Embedded C. It reads several sensors, timestamps the readings using an I²C real-time clock (RTC), and sends them to a PC terminal over UART.

## Features

- Date and time from an I²C RTC
- Temperature from the internal 10-bit ADC, averaged over 20 samples
- Potentiometer voltage and light level (LDR) from an external 12-bit MCP3204 ADC over SPI
- Flame and vibration detection through digital inputs
- LED warning when the average temperature is above 35 °C
- Periodic readings triggered by a Timer1 interrupt
- Serial output at 9600 baud

## Hardware

| Component | Purpose |
|---|---|
| LPC2129 | Main controller |
| I²C RTC (address `0xD0`, e.g. DS1307) | Date and time |
| Analog temperature sensor (10 mV/°C) | Temperature, via internal ADC |
| MCP3204 | External 12-bit SPI ADC |
| Potentiometer and LDR | Analog inputs to the MCP3204 |
| Flame and vibration sensors | Digital inputs |
| LED (active LOW) | Temperature warning |
| USB-to-serial or RS-232 interface | Connection to the PC |

## Pin Connections

| Signal | Connection |
|---|---|
| UART0 TXD / RXD | P0.0 / P0.1 |
| I²C SCL / SDA | P0.2 / P0.3 |
| SPI0 SCK / MISO / MOSI | P0.4 / P0.5 / P0.6 |
| MCP3204 chip select | P0.7 |
| LED | P0.5 (see Known Issues) |
| Flame sensor (LOW = flame) | P0.14 |
| Vibration sensor (HIGH = vibration) | P0.15 |
| Temperature sensor | P0.28 (AD0.1) |
| Potentiometer | MCP3204 CH1 |
| LDR | MCP3204 CH2 |

## Project Structure

| File | Description |
|---|---|
| `main.c` | Initialization, sensor reading and output |
| `header.c` | Type definitions and function declarations (rename to `header.h`) |
| `adc_driver.c` | Internal ADC and MCP3204 functions |
| `i2c_driver.c` | I²C send and receive |
| `spi_driver.c` | SPI0 setup and transfer |
| `uart0_driver.c` | UART0 setup, transmit and receive |
| `timerint.c` | Timer1 and interrupt setup |
| `Real-Time_Data_Acquisition_System 27.pptx` | Project presentation |

## How It Works

1. Initialize the LED, Timer1, UART0, I²C, internal ADC and SPI.
2. Write the starting date and time to the RTC.
3. Wait for the Timer1 flag.
4. Read the time and date from the RTC.
5. Take 20 temperature samples, 50 ms apart, and average them.
6. Read the potentiometer and LDR.
7. Check the flame and vibration sensors.
8. Update the LED, send the readings over UART0, and repeat from step 3.

## Calculations

| Reading | Formula |
|---|---|
| Temperature (°C) | `((ADC × 3.3 / 1023) − 0.05) / 0.01` |
| Potentiometer (V) | `ADC × 5.0 / 4095` |
| Light (%) | `ADC × 100 / 4095` |

## Requirements

- Keil µVision with ARM7 (LPC2129) support
- Flash Magic or another LPC2000 programming tool
- A serial terminal such as PuTTY or Tera Term

## Sample Output

Values are illustrative.

```
DATE AND TIME
14:00:06
17:12:26

Sensor Station
Temperature: 28.45 C
VTG: 2.50 V
LIGHT: 63.20%
Flame: Not Detected
Vibration: Not Detected
```

The date is shown as `DD:MM:YY`.

## Known Issues

- **Pin conflict:** the LED is defined on P0.5, which is also SPI0 MISO. Move the LED to a free GPIO pin and update `LED` in `main.c`.
- **RTC reset:** the starting date and time are written on every power-up or reset.
- **Reading interval:** `T1MR0 = 5` gives a 6-second period. Use `T1MR0 = 4` for 5 seconds.

## Future Scope

- Wi-Fi or Bluetooth monitoring
- Adjustable temperature limit
- LCD display, buzzer and SMS alerts
- Live graphs on a PC
- Automatic fan control using a relay
- Low-power battery operation

## Author

**Yarramaku Lokesh**
