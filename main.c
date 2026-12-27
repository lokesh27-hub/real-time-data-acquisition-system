
#include <LPC21xx.H>
#include <stdio.h>
#include "header.h"

#define FLAME      ((IOPIN0 >> 14) & 1)
#define VIBRATION  ((IOPIN0 >> 15) & 1)
#define LED        (1 << 5)

volatile unsigned int flag1;

int main()
{
    u8 m, h, s, D, M, Y;
    u32 adc = 0;
    float ldr;
    u32 i;
    float temp;
    float temp_sum = 0;
    float temp_avg = 0;
    float pot;
    float vout = 0;
    char a[100];

    IODIR0 = LED;
    IOSET0 = LED;

    vic_for_timer1();
    uart0_init(9600);
    i2c_init();
    adc_init();
    spi0_init();

    // Initialize RTC using I2C
    i2c_send(0xD0, 0x2, 0x14);  // Hours
    i2c_send(0xD0, 0x1, 0x00);  // Minutes
    i2c_send(0xD0, 0x0, 0x00);  // Seconds

    i2c_send(0xD0, 0x4, 0x17);  // Date
    i2c_send(0xD0, 0x5, 0x12);  // Month
    i2c_send(0xD0, 0x6, 0x26);  // Year

    while (1)
    {
        if (flag1 == 1)
        {
            flag1 = 0;

            uart0_tx_string("\r\n");
            uart0_tx_string("\r\nDATE AND TIME");
            uart0_tx_string("\r\n");

            // Read RTC time
            h = i2c_receive(0xD1, 0x2);
            m = i2c_receive(0xD1, 0x1);
            s = i2c_receive(0xD1, 0x0);

            // Display hours
            uart0_tx((h / 0x10) + 48);
            uart0_tx((h % 0x10) + 48);
            uart0_tx(':');

            // Display minutes
            uart0_tx((m / 0x10) + 48);
            uart0_tx((m % 0x10) + 48);
            uart0_tx(':');

            // Display seconds
            uart0_tx((s / 0x10) + 48);
            uart0_tx((s % 0x10) + 48);

            uart0_tx_string("\r\n");

            // Read RTC date
            D = i2c_receive(0xD1, 0x4);
            M = i2c_receive(0xD1, 0x5);
            Y = i2c_receive(0xD1, 0x6);

            // Display date
            uart0_tx((D / 0x10) + 48);
            uart0_tx((D % 0x10) + 48);
            uart0_tx(':');

            // Display month
            uart0_tx((M / 0x10) + 48);
            uart0_tx((M % 0x10) + 48);
            uart0_tx(':');

            // Display year
            uart0_tx((Y / 0x10) + 48);
            uart0_tx((Y % 0x10) + 48);

            uart0_tx_string("\r\n");

            // Temperature sensor
            uart0_tx_string("\r\nSensor Station");

            temp_sum = 0;

            for (i = 0; i < 20; i++)
            {
                adc = adc_read(1);

                vout = (adc * 3.3) / 1023;
                temp = (vout - 0.05) / 0.01;

                temp_sum += temp;

                delay_ms(50);
            }

            temp_avg = temp_sum / 20;

            sprintf(a, "\r\nTemperature: %.2f C", temp_avg);

            if (temp_avg > 35)
                IOCLR0 = LED;
            else
                IOSET0 = LED;

            uart0_tx_string(a);

            // Potentiometer
            adc = mcp3204_adc_read(1);

            pot = ((adc * 5.0) / 4095.0);

            sprintf(a, "\r\nVTG: %.2f V", pot);

            uart0_tx_string(a);

            // LDR sensor
            adc = mcp3204_adc_read(2);

            ldr = ((float)adc / 4095.0) * 100;

            sprintf(a, "\r\nLIGHT: %.2f%%", ldr);

            uart0_tx_string(a);

            // Flame sensor
            if (FLAME == 0)
            {
                uart0_tx_string("\r\nFlame: Detected");
            }
            else
            {
                uart0_tx_string("\r\nFlame: Not Detected");
            }

            // Vibration sensor
            if (VIBRATION == 1)
            {
                uart0_tx_string("\r\nVibration: Detected");
            }
            else
            {
                uart0_tx_string("\r\nVibration: Not Detected");
            }

            uart0_tx_string("\r\n");
        }
    }
}
