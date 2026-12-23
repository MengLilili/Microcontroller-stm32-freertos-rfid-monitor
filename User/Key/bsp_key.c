/**
  ******************************************************************************
  * @file    bsp_key.c
  * @author  fire
  * @version V1.0
  * @date    2013-xx-xx
  * @brief   按键应用bsp（扫描模式）
  ******************************************************************************
  * @attention
  *
  * 实验平台:野火 F103-霸道 STM32 开发板 
  * 论坛    :http://www.firebbs.cn
  * 淘宝    :https://fire-stm32.taobao.com
  *
  ******************************************************************************
  */ 
  
#include "./key/bsp_key.h"  
#include "bsp_usart.h"
#include "./dwt_delay/core_delay.h"  

/**
  * @brief  配置按键用到的I/O口
  * @param  无
  * @retval 无
  */
void Key_GPIO_Config(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	/*开启按键端口的时钟*/
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA,ENABLE);
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOE|RCC_APB2Periph_GPIOC,ENABLE);
	//设置行设置为推挽输出
	//选择按键的引脚
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_8; 
	// 设置按键的引脚为推挽输出
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 
	// 设置按键的引脚速度
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	//使用结构体初始化按键
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	
	//选择按键的引脚
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3|GPIO_Pin_5; 
	// 设置按键的引脚为推挽输出
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 
	// 设置按键的引脚速度
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	//使用结构体初始化按键
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	
//	//选择按键的引脚
//	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12; 
//	// 设置按键的引脚为推挽输出
//	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 
//	// 设置按键的引脚速度
//	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
//	//使用结构体初始化按键
//	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	//选择按键的引脚
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5; 
	// 设置按键的引脚为推挽输出
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 
	// 设置按键的引脚速度
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	//使用结构体初始化按键
	GPIO_Init(GPIOE, &GPIO_InitStructure);

	//设置列设置为下拉输入
	//选择按键的引脚
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4|GPIO_Pin_6; 
	// 设置按键的引脚为下拉输入
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD; 
	//使用结构体初始化按键
	GPIO_Init(GPIOC, &GPIO_InitStructure);
	
	//选择按键的引脚
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4; 
	// 设置按键的引脚为下拉输入
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD; 
	//使用结构体初始化按键
	GPIO_Init(GPIOE, &GPIO_InitStructure);
    
    //选择按键的引脚
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12; 
	// 设置按键的引脚为下拉输入
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD; 
	//使用结构体初始化按键
	GPIO_Init(GPIOA, &GPIO_InitStructure);
}

 /*
 * 函数名：Key_Scan
 * 描述  ：检测是否有按键按下
 * 输入  ：GPIOx：x 可以是 A，B，C，D或者 E
 *		     GPIO_Pin：待读取的端口位 	
 * 输出  ：KEY_OFF(没按下按键)、KEY_ON（按下按键）
 */
uint8_t Key_Scan(GPIO_TypeDef* GPIOx,uint16_t GPIO_Pin)
{			
	/*检测是否有按键按下 */
	if(GPIO_ReadInputDataBit(GPIOx,GPIO_Pin) == KEY_ON )  
	{	 
		/*等待按键释放 */
		while(GPIO_ReadInputDataBit(GPIOx,GPIO_Pin) == KEY_ON);   
		return 	KEY_ON;	 
	}
	else
		return KEY_OFF;
}

char Key4X4_Scan(u8 mode)
{
	uint8_t key =0;
	static u8 key_up = 0;
	if(mode)
		key_up = 1;
	r1 = 1;
	r2 = 1;
	r3 = 1;
	r4 = 1;
	if((c1 == 1||c2 == 1||c3 == 1||c4 == 1)&&key_up)
	{
  		Delay_ms(10);
		key_up = 0;
        
        r1 = 1;
		r2 = 0;
		r3 = 0;
		r4 = 0;
        
		if(c1 == 1)
			key = 1;
		else if(c2 == 1)
			key = 2;
		else if(c3 == 1)
			key = 3;
		else if(c4 == 1)
			key = 4;
        
		r1 = 0;
		r2 = 1;
        r3 = 0;
		r4 = 0;
        Delay_ms(1);
		if(c1 == 1)
			key = 5;
		else if(c2 == 1)
			key = 6;
		else if(c3 == 1)
			key = 7;
		else if(c4 == 1)
			key = 8;
        
        r1 = 0;
		r2 = 0;
        r3 = 1;
		r4 = 0;
        Delay_ms(1);
		if(c1 == 1)
			key = 9;
		else if(c2 == 1)
			key = 10;
		else if(c3 == 1)
			key = 11;
		else if(c4 == 1)
			key = 12;

		r1 = 0;
		r2 = 0;
        r3 = 0;
		r4 = 1;
        Delay_ms(1);
		if(c1 == 1)
			key = 13;
		else if(c2 == 1)
			key = 14;
		else if(c3 == 1)
			key = 15;
		else if(c4 == 1)
			key = 16;
		return key;
	}
	else 
	{
		r1 = 1;
		r2 = 1;
		r3 = 1;
		r4 = 1;
		if(c1 == 0||c2 == 0||c3 == 0||c4 == 0)
			key_up = 1;
		return 0;
	}
}

//char Key4X4_Scan(u8 mode)
//{
//    
//}


/*********************************************END OF FILE**********************/
