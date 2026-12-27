#include <LPC21xx.H>
#include"header.h"
void uart0_init(unsigned int baud)
{
int pclk,result;
if(VPBDIV==0x0)
pclk=15000000;
else if(VPBDIV==0x1)
pclk=60000000;
else if(VPBDIV==0x2)
pclk=30000000;
result=pclk/(16*baud);
PINSEL0|=0x5;
U0LCR=0X83;
U0DLL=result&0xff;
U0DLM=result&0xff00;
U0LCR=0X03;
}
#define THRE ((U0LSR>>5)&1)
void uart0_tx(unsigned int data)
{
U0THR=data;
while(THRE==0);
}
#define RDR (U0LSR&1)
unsigned char uart0_rx()
{
while(RDR==0);
return U0RBR;
}
void uart0_tx_string(char *ptr)
{
while(*ptr!=0)
{
uart0_tx(*ptr++);
}
}
void uart0_rx_string(char *p,unsigned int size)
{
int i;
for(i=0;i<size;i++)
{
while(RDR==0);
p[i]=U0RBR;
if(p[i]=='\r')
break;
}
p[i]='\0';
}
void uart0_tx_integer(int num)
{
int a[10],i=0;
if(num==0)
{
uart0_tx('0');
}
if(num<0)
{
num=-num;
uart0_tx('-');
}
while(num>0)
{
a[i]=num%10+48;
num=num/10;
i++;
}
for(i=i-1;i>=0;i--)
{
uart0_tx(a[i]);
}
}
int uart0_rx_integer(void)
{
int i,num;
char s[20];
uart0_rx_string(s,10);
if(s[0]=='-'||s[0]=='+')
i=1;
else
i=0;
for(i=0,num=0;s[i];i++)
{
num=num*10+(s[i]-'0');
}
if(s[0]=='-')
num=-num;
return num;
}
