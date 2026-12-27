//MCP3204
#include <LPC21xx.H>
#include "header.h"
#define cs0 (1<<7)
u32 mcp3204_adc_read(u8 ch_num){
u8 b,c;
u32 result=0;
ch_num=ch_num<<6;
IOCLR0=cs0;
spi0(0X06);
b=spi0(ch_num);
c=spi0(0x00);
IOSET0=cs0;
b=b&0X0F;
result=(b<<8)|c;
return result;
}
//ADC_DRIVER.C
//---------------
#include<lpc21xx.h>
#include"header.h"
void adc_init()
{
PINSEL1|=0x15400000;
ADCR=0x00200400;
}
unsigned int adc_read(unsigned int ch_num)
{
unsigned int result;
ADCR|=(1<<ch_num);
ADCR|=(1<<24);
while(((ADDR>>31)&1)==0);
ADCR^=(1<<24);
ADCR^=(1<<ch_num);
result=(ADDR>>6)&0x3FF;
return result;
}
