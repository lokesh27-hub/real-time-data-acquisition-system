#include<LPC21xx.h>
#include"header.h"
extern unsigned int flag1;
void timer1_handler(void)__irq
{
flag1=1;
T1IR=1;
VICVectAddr=0;
}
void vic_for_timer1(void)
{
T1PC=0;
T1PR=14999999;
T1MR0=5;
T1MCR=3;
VICIntSelect=0;
VICVectCntl0=5|(1<<5);
VICVectAddr0=(unsigned int)timer1_handler;
VICIntEnable=1<<5;
T1TCR=1;
}
