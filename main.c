#include <STC15F104E.h>
#include <intrins.h>
typedef unsigned char u8;
//#define mg P54
bit flag = 0;
sbit mg = P3^3;


void Timer0Init(void)		//100微秒@33.1776MHz
{
	AUXR |= 0x80;		//定时器时钟1T模式
	TMOD &= 0xF0;		//设置定时器模式
	TL0 = 0x0A;		//设置定时初值
	TH0 = 0xF3;		//设置定时初值
	TF0 = 0;		//清除TF0标志
	TR0 = 0;		//默认定时器0不计时
}

void init_timer(void){
	EA = 1; //开启中断，定时器
	ET0 = 1; //启用timer0
	Timer0Init();
}

 //标准mg90s舵机死区为5μs

void delay_100us(u8 rate){
	u8 i = 0;
	while(i<rate){
		TR0=1; //开始计时
		while(flag!=1);//等待计时结束
		flag=0;  //重置定时
		i++;
	}
}

void handle_timer0(void)interrupt 1 {
	TR0 = 0;		//定时器0停止计时
	TF0 = 0;		//清除TF0标志
	TL0 = 0x0A;		
	TH0 = 0xF3;		//重置为初始时间
	flag = 1;   //让wait_100us的循环结束
}


 //标准mg90s舵机信号周期为20ms


void pwm_ctl(u8 rate){
	mg = 1;//发送脉冲
	delay_100us(rate);
	mg = 0;
	delay_100us(200-rate);//补全完整的周期
}

void main(void) {
	u8 i =5;
	init_timer();
while(1){
		pwm_ctl(12);
	}
}