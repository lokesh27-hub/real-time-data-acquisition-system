#include <LPC21xx.H>
#include "header.h"
void i2c_init(void)
{
// Configure P0.2 as SCL0 and P0.3 as SDA0
PINSEL0 &= ~(0xF0);
PINSEL0 |= 0x50;
// Enable I2C
I2CONSET = (1<<6);
// Configure I2C clock
I2SCLH = 75;
I2SCLL = 75;
}
#define SI ((I2CONSET>>3)&1)
void i2c_send(u8 sa, u8 mr, u8 data)
{
/* Step1: Generate START condition */
I2CONSET = (1<<5);
I2CONCLR = (1<<3);
while(SI == 0);
if(I2STAT != 0x08)
{
uart0_tx_string("Err: START\r\n");
goto exit;
}
I2CONCLR = (1<<5);
/* Step2: Send SA+W and check ACK */
I2DAT = sa & 0xFE;
I2CONCLR = (1<<3);
while(SI == 0);
if(I2STAT != 0x18)
{
uart0_tx_string("Err: SA+W\r\n");
goto exit;
}
/* Step3: Send Memory Address */
I2DAT = mr;
I2CONCLR = (1<<3);
while(SI == 0);
if(I2STAT != 0x28)
{
uart0_tx_string("Err: Mr Addr\r\n");
goto exit;
}
/* Step4: Send Data */
I2DAT = data;
I2CONCLR = (1<<3);
while(SI == 0);
if(I2STAT != 0x28)
{
uart0_tx_string("Err: Data\r\n");
goto exit;
}
/* Step5: Generate STOP condition */
exit:
I2CONSET = (1<<4);
I2CONCLR = (1<<3);
}
u8 i2c_receive(u8 sa, u8 mr)
{
u8 temp = 0;
/* Step1: Generate START condition */
I2CONSET = (1<<5);
I2CONCLR = (1<<3);
while(SI == 0);
if(I2STAT != 0x08)
{
uart0_tx_string("Err: START\r\n");
goto exit;
}
I2CONCLR = (1<<5);
/* Step2: Send SA+W */
I2DAT = sa & 0xFE;
I2CONCLR = (1<<3);
while(SI == 0);
if(I2STAT != 0x18)
{
uart0_tx_string("Err: SA+W\r\n");
goto exit;
}
/* Step3: Send Memory Address */
I2DAT = mr;
I2CONCLR = (1<<3);
while(SI == 0);
if(I2STAT != 0x28)
{
uart0_tx_string("Err: Mr Addr\r\n");
goto exit;
}
/* Step4: Generate Repeated START */
I2CONSET = (1<<5);
I2CONCLR = (1<<3);
while(SI == 0);
if(I2STAT != 0x10)
{
uart0_tx_string("Err: Repeated START\r\n");
goto exit;
}
I2CONCLR = (1<<5);
/* Step5: Send SA+R */
I2DAT = sa ;
I2CONCLR = (1<<3);
while(SI == 0);
if(I2STAT != 0x40)
{
uart0_tx_string("Err: SA+R\r\n");
goto exit;
}
/* Step6: Receive Data with NACK */
//I2CONCLR = (1<<2); // AA = 0
I2CONCLR = (1<<3); // Clear SI
while(SI == 0);
if(I2STAT != 0x58)
{
uart0_tx_string("Err: Data Receive\r\n");
goto exit;
}
temp = I2DAT;
/* Step7: Generate STOP condition */
exit:
I2CONSET = (1<<4);
I2CONCLR = (1<<3);
/* Step8: Return Data */
return temp;
}
