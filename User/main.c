/**
  *********************************************************************
  * @file    main.c
  * @author  fire
  * @version V1.0
  * @date    2018-xx-xx
  * @brief   FreeRTOS v9.0.0 + STM32 动态创建任务
  *********************************************************************
  * @attention
  *
  * 实验平台:野火 STM32全系列开发板 
  * 论坛    :http://www.firebbs.cn
  * 淘宝    :https://fire-stm32.taobao.com
  *
  **********************************************************************
  */ 
 
/*
*************************************************************************
*                             包含的头文件
*************************************************************************
*/ 
/* FreeRTOS头文件 */
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"
#include "event_groups.h"
/* 开发板硬件bsp头文件 */
#include "bsp_led.h"
#include "bsp_usart.h"
#include "./key/bsp_key.h"
#include "./adc/bsp_adc.h"
#include "./lcd/bsp_ili9341_lcd.h"
#include "./dht11/bsp_dht11.h"
#include "./dwt_delay/core_delay.h"
#include "./GeneralTim/bsp_GeneralTim.h"
#include "./RC522/rc522_config.h"
#include "./RC522/rc522_function.h"
#include "./ESP8266/bsp_esp8266_test.h"
#include "./ESP8266/bsp_esp8266.h"
/**************************** 任务句柄 ********************************/
/* 
 * 任务句柄是一个指针，用于指向一个任务，当任务创建好之后，它就具有了一个任务句柄
 * 以后我们要想操作这个任务都需要通过这个任务句柄，如果是自身的任务操作自己，那么
 * 这个句柄可以为NULL。
 */
 /* 创建任务句柄 */
static TaskHandle_t AppTaskCreate_Handle = NULL;
/* LED任务句柄 */
static TaskHandle_t KEY_Task_Handle = NULL;
/* LED任务句柄 */
//static TaskHandle_t Event_Task_Handle = NULL;
/* DHT11任务句柄 */
static TaskHandle_t DHT11_Task_Handle = NULL;
/* RFID_Task任务句柄 */
static TaskHandle_t RFID_Task_Handle = NULL;
/* ESP8266_Task任务句柄 */
static TaskHandle_t ESP8266_Task_Handle = NULL;
/********************************** 内核对象句柄 *********************************/
/*
 * 信号量，消息队列，事件标志组，软件定时器这些都属于内核的对象，要想使用这些内核
 * 对象，必须先创建，创建成功之后会返回一个相应的句柄。实际上就是一个指针，后续我
 * 们就可以通过这个句柄操作这些内核对象。
 *
 * 内核对象说白了就是一种全局的数据结构，通过这些数据结构我们可以实现任务间的通信，
 * 任务间的事件同步等各种功能。至于这些功能的实现我们是通过调用这些内核对象的函数
 * 来完成的
 * 
 */
EventGroupHandle_t Event_Handle =NULL;
 
/******************************* 全局变量声明 ************************************/
/*
 * 当我们在写应用程序的时候，可能需要用到一些全局变量。
 */
typedef struct
{
    uint32_t VID;
    char PID[10];
    uint8_t Tin;
    uint8_t Tout;
    uint8_t TinDH;
    uint8_t TinDL;
    uint8_t LXin;
    uint8_t LXD;
    uint8_t SpeedM1;
    uint8_t SpeedM2;
    uint8_t Bright;
    uint8_t VStatus;
}Coach_Data_TypeDef; 


Coach_Data_TypeDef Coach_Data = 
{
    .TinDH = 50,
    .TinDL = 10,
    .LXD = 50,
};

extern __IO uint16_t ADC_ConvertedValue;
uint8_t speedM1 = 4;
uint8_t speedM2 = 4;
uint8_t bright = 4;
/******************************* 宏定义 ************************************/
/*
 * 当我们在写应用程序的时候，可能需要用到一些宏定义。
 */

#define KEY1_EVENT   (0x01 << 0)//设置事件掩码的位0
#define DHT11_EVENT  (0x01 << 1)//设置事件掩码的位1
#define RFID_EVENT   (0x01 << 2)//设置事件掩码的位2
/*
*************************************************************************
*                             函数声明
*************************************************************************
*/
static void AppTaskCreate(void);/* 用于创建任务 */

static void KEY_Task(void* parameter);/* KEY_Task任务实现 */

//static void Event_Task(void* pvParameters);/* LCD_Task任务实现 */

static void DHT11_Task(void* parameter);/* DHT11_Task任务实现 */

static void RFID_Task(void* parameter);
  
static void ESP8266_Task(void* parameter);
    
static void BSP_Init(void);/* 用于初始化板载相关资源 */

  
/*****************************************************************
  * @brief  主函数
  * @param  无
  * @retval 无
  * @note   第一步：开发板硬件初始化 
            第二步：创建APP应用任务
            第三步：启动FreeRTOS，开始多任务调度
  ****************************************************************/
int main(void)
{	
  BaseType_t xReturn = pdPASS;/* 定义一个创建信息返回值，默认为pdPASS */

  /* 开发板硬件初始化 */
  BSP_Init();
  printf("这是一个[野火]-STM32全系列开发板-FreeRTOS-动态创建任务!\r\n");
   /* 创建AppTaskCreate任务 */
  xReturn = xTaskCreate((TaskFunction_t )AppTaskCreate,  /* 任务入口函数 */
                        (const char*    )"AppTaskCreate",/* 任务名字 */
                        (uint16_t       )512,  /* 任务栈大小 */
                        (void*          )NULL,/* 任务入口函数参数 */
                        (UBaseType_t    )1, /* 任务的优先级 */
                        (TaskHandle_t*  )&AppTaskCreate_Handle);/* 任务控制块指针 */ 
  /* 启动任务调度 */           
  if(pdPASS == xReturn)
    vTaskStartScheduler();   /* 启动任务，开启调度 */
  else
    return -1;  
  
  while(1);   /* 正常不会执行到这里 */    
}


/***********************************************************************
  * @ 函数名  ： AppTaskCreate
  * @ 功能说明： 为了方便管理，所有的任务创建函数都放在这个函数里面
  * @ 参数    ： 无  
  * @ 返回值  ： 无
  **********************************************************************/
static void AppTaskCreate(void)
{
  BaseType_t xReturn = pdPASS;/* 定义一个创建信息返回值，默认为pdPASS */
  
  taskENTER_CRITICAL();           //进入临界区
    /* 创建 Event_Handle */
  Event_Handle = xEventGroupCreate();	 
  if(NULL != Event_Handle)
    printf("Event_Handle 事件创建成功!\r\n");
  xReturn = xTaskCreate((TaskFunction_t )KEY_Task, /* 任务入口函数 */
                        (const char*    )"KEY_Task",/* 任务名字 */
                        (uint16_t       )128,   /* 任务栈大小 */
                        (void*          )NULL,	/* 任务入口函数参数 */
                        (UBaseType_t    )4,	    /* 任务的优先级 */
                        (TaskHandle_t*  )&KEY_Task_Handle);/* 任务控制块指针 */
  if(pdPASS == xReturn)
    printf("创建KEY_Task任务成功!\r\n");
  
//  /* 创建LCD_Task任务 */
//  xReturn = xTaskCreate((TaskFunction_t )Event_Task, /* 任务入口函数 */
//                        (const char*    )"Event_Task",/* 任务名字 */
//                        (uint16_t       )128,   /* 任务栈大小 */
//                        (void*          )NULL,	/* 任务入口函数参数 */
//                        (UBaseType_t    )3,	    /* 任务的优先级 */
//                        (TaskHandle_t*  )&Event_Task_Handle);/* 任务控制块指针 */
//  if(pdPASS == xReturn)
//    printf("创建LCD_Task任务成功!\r\n");
  /* 创建DHT11_Task任务 */
  xReturn = xTaskCreate((TaskFunction_t )DHT11_Task, /* 任务入口函数 */
                        (const char*    )"DHT11_Task",/* 任务名字 */
                        (uint16_t       )128,   /* 任务栈大小 */
                        (void*          )NULL,	/* 任务入口函数参数 */
                        (UBaseType_t    )8,	    /* 任务的优先级 */
                        (TaskHandle_t*  )&DHT11_Task_Handle);/* 任务控制块指针 */
  if(pdPASS == xReturn)
    printf("创建DHT11_Task任务成功!\r\n");
  
  /* 创建RFID_Task任务 */
  xReturn = xTaskCreate((TaskFunction_t )RFID_Task, /* 任务入口函数 */
                        (const char*    )"RFID_Task",/* 任务名字 */
                        (uint16_t       )128,   /* 任务栈大小 */
                        (void*          )NULL,	/* 任务入口函数参数 */
                        (UBaseType_t    )3,	    /* 任务的优先级 */
                        (TaskHandle_t*  )&RFID_Task_Handle);/* 任务控制块指针 */
  if(pdPASS == xReturn)
    printf("创建RFID_Task任务成功!\r\n");
  /* 创建ESP8266_Task任务 */
  xReturn = xTaskCreate((TaskFunction_t )ESP8266_Task, /* 任务入口函数 */
                        (const char*    )"ESP8266_Task",/* 任务名字 */
                        (uint16_t       )128,   /* 任务栈大小 */
                        (void*          )NULL,	/* 任务入口函数参数 */
                        (UBaseType_t    )5,	    /* 任务的优先级 */
                        (TaskHandle_t*  )&ESP8266_Task_Handle);/* 任务控制块指针 */
  if(pdPASS == xReturn)
    printf("创建ESP8266_Task任务成功!\r\n");
  
  vTaskDelete(AppTaskCreate_Handle); //删除AppTaskCreate任务
  
  taskEXIT_CRITICAL();            //退出临界区
}

/**********************************************************************
  * @ 函数名  ： LED_Task
  * @ 功能说明： LED_Task任务主体
  * @ 参数    ：   
  * @ 返回值  ： 无
  ********************************************************************/
static void KEY_Task(void* parameter)
{	
    char key;
    char dispBuff[50];
    while (1)
    {
        key = Key4X4_Scan(0);
        
        if(key != 0)
        {
            printf("%d\r\n",key);
        }
        switch(key)
        {
            case 1:
            {
                speedM1 += 2;
                if(speedM1 > 20)
                {
                    speedM1 = 20;
                }
                TIM_SetCompare1(GENERAL_TIM,speedM1);
                break;
            }
            case 2:
            {
                speedM1 -= 2;
                if(speedM1 < 2)
                {
                    speedM1 = 2;
                }
                TIM_SetCompare1(GENERAL_TIM,speedM1);
                break;
            }
            case 3:
            {
                TIM_OC1PolarityConfig(GENERAL_TIM,TIM_OCPolarity_High);
                LEDM(ON);
                break;
            }
            case 4:
            {
                TIM_OC1PolarityConfig(GENERAL_TIM,TIM_OCPolarity_Low);
                LEDM(OFF);
                break;
            }
            case 5:
            {
                speedM2 += 2;
                if(speedM2 > 20)
                {
                    speedM2 = 20;
                }
                TIM_SetCompare2(GENERAL_TIM,speedM2);
                break;
            }
            case 6:
            {
                speedM2 -= 2;
                if(speedM2 < 2)
                {
                    speedM2 = 2;
                }
                TIM_SetCompare2(GENERAL_TIM,speedM2);
                break;
            }
            case 7:
            {
                bright += 2;
                if(bright > 20)
                {
                    bright = 20;
                }
                TIM_SetCompare3(GENERAL_TIM,bright);
                break;
            }
            case 8:
            {
                bright -= 2;
                if(bright < 2)
                {
                    bright = 2;
                }
                TIM_SetCompare3(GENERAL_TIM,bright);
                break;
            }
            case 9:
            {
                Coach_Data.TinDH += 1;
                break;
            }
            case 10:
            {
                Coach_Data.TinDH -= 1;
                break;
            }
            case 11:
            {
                Coach_Data.TinDL += 1;
                break;
            }
            case 12:
            {
                Coach_Data.TinDL -= 1;
                break;
            }
            case 13:
            {
                Coach_Data.LXD += 1;
                break;
            }         
            case 14:
            {
                Coach_Data.LXD -= 1;
                break;
            }
        }
        Coach_Data.SpeedM1 = 100 * speedM1 / GENERAL_TIM_Period;
        Coach_Data.SpeedM2 = 100 * speedM2 / GENERAL_TIM_Period;
        Coach_Data.Bright = 100 * bright / GENERAL_TIM_Period;
        sprintf(dispBuff,"SpeedM1 : %d%%",Coach_Data.SpeedM1);
        LCD_ClearLine(LINE(10));	/* 清除单行文字 */
        ILI9341_DispStringLine_EN(LINE(10),dispBuff);
        
        sprintf(dispBuff,"SpeedM2 : %d%%",Coach_Data.SpeedM2);
        LCD_ClearLine(LINE(11));	/* 清除单行文字 */
        ILI9341_DispStringLine_EN(LINE(11),dispBuff);
        
        sprintf(dispBuff,"Bright : %d%%",Coach_Data.Bright);
        LCD_ClearLine(LINE(12));	/* 清除单行文字 */
        ILI9341_DispStringLine_EN(LINE(12),dispBuff);
        
        sprintf(dispBuff,"Upper Limit Threshold : %d",Coach_Data.TinDH);
        LCD_ClearLine(LINE(7));	/* 清除单行文字 */
        ILI9341_DispStringLine_EN(LINE(7),dispBuff);
        sprintf(dispBuff,"Lower Limit threshold : %d",Coach_Data.TinDL);
        LCD_ClearLine(LINE(8));	/* 清除单行文字 */
        ILI9341_DispStringLine_EN(LINE(8),dispBuff);
        
        sprintf(dispBuff,"Illumination Threshold: %d",Coach_Data.LXD);
        LCD_ClearLine(LINE(13));	/* 清除单行文字 */
        ILI9341_DispStringLine_EN(LINE(14),dispBuff);
        
        xEventGroupSetBits(Event_Handle,KEY1_EVENT);
        vTaskDelay(100);
    }
}
/**********************************************************************
  * @ 函数名  ： DHT11_Task
  * @ 功能说明： DHT11_Task任务主体
  * @ 参数    ：   
  * @ 返回值  ： 无
  ********************************************************************/
static void DHT11_Task(void* parameter)
{	
    char dispBuff[100];
    DHT11_Data_TypeDef DHT11_Data1;
    DHT11_Data_TypeDef DHT11_Data2;
    while (1)
    {
        if( DHT11_Read1_TempAndHumidity ( & DHT11_Data1 ) == SUCCESS)
        {
            
//            xEventGroupSetBits(Event_Handle,DHT11_EVENT);
            
            sprintf(dispBuff,"Indoor temperature: %d.%d ",DHT11_Data1.temp_int, DHT11_Data1.temp_deci);
            LCD_ClearLine(LINE(5));	/* 清除单行文字 */
            ILI9341_DispStringLine_EN(LINE(5),dispBuff);
            
            
            Coach_Data.Tin = DHT11_Data1.temp_int;
        }
        if( DHT11_Read2_TempAndHumidity ( & DHT11_Data2 ) == SUCCESS)
        {
//            xEventGroupSetBits(Event_Handle,DHT11_EVENT);
            sprintf(dispBuff,"Outside Temperature: %d.%d ",DHT11_Data2.temp_int, DHT11_Data2.temp_deci);
            LCD_ClearLine(LINE(6));	/* 清除单行文字 */
            ILI9341_DispStringLine_EN(LINE(6),dispBuff);
            Coach_Data.Tout = DHT11_Data2.temp_int;
        }
        vTaskDelay(5000);
    }
}
/**********************************************************************
  * @ 函数名  ： RFID_Task
  * @ 功能说明： RFID_Task任务主体
  * @ 参数    ：   
  * @ 返回值  ： 无
  ********************************************************************/
static void RFID_Task(void* parameter)
{
    uint8_t KeyValue[]={0xFF ,0xFF, 0xFF, 0xFF, 0xFF, 0xFF};   // 卡A密钥
    uint8_t i;
    char cStr [ 30 ];
    uint8_t ucArray_ID[ 4 ];    /*先后存放IC卡的类型和UID(IC卡序列号)*/                                                                                         
	uint8_t ucStatusReturn;      /*返回状态*/
    PcdReset (); 
    /*设置工作方式*/   
	M500PcdConfigISOType ( 'A' );
    while(1)
    {
        /* 按照流程操作 RC522 ,否者会导致操作失败 */  
        /*寻卡*/
        if ( ( ucStatusReturn = PcdRequest ( PICC_REQALL, ucArray_ID ) ) != MI_OK )
        {
            LCD_ClearLine(LINE(2));	/* 清除单行文字 */
            /*若失败再次寻卡*/
            ucStatusReturn = PcdRequest ( PICC_REQALL, ucArray_ID ); //PICC_REQALL   PICC_REQIDL
        }

        if ( ucStatusReturn == MI_OK  )
        {
    //        printf ( "寻卡成功\n" );
        /*防冲撞（当有多张卡进入读写器操作范围时，防冲突机制会从其中选择一张进行操作）*/
            if ( PcdAnticoll ( ucArray_ID ) == MI_OK )                                                                   
            {
                PcdSelect(ucArray_ID);			

                PcdAuthState( PICC_AUTHENT1A, 0x11, KeyValue, ucArray_ID );//校验密码 
                sprintf ( cStr, "%02X%02X%02X%02X",ucArray_ID [0], ucArray_ID [1], ucArray_ID [2],ucArray_ID [3] );
                for(i=0;cStr[i]!=0;i++)
                {
                    *(Coach_Data.PID+i)=cStr[i];
                }
                sprintf(cStr,"RID: %s",Coach_Data.PID);
                LCD_ClearLine(LINE(2));	/* 清除单行文字 */
                ILI9341_DispStringLine_EN(LINE(2),cStr);
                printf("%s\r\n",cStr);
                xEventGroupSetBits(Event_Handle,RFID_EVENT);
                PcdHalt();  
            }
        }
        vTaskDelay(1000);
    }
}
/**********************************************************************
  * @ 函数名  ： RFID_Task
  * @ 功能说明： RFID_Task任务主体
  * @ 参数    ：   
  * @ 返回值  ： 无
  ********************************************************************/
static void ESP8266_Task(void* parameter)
{
    EventBits_t r_event;
    cJSON * json;
    cJSON * object;
    char dispBuff[100];
    while(1)
    {
        
        ESP8266_reconnect();
        json = ESP8266_CheckjsonData();
        if(json != NULL)
        {
            object = cJSON_GetObjectItem(json,"TinDH");
            Coach_Data.TinDH = object->valueint;
            
            object = cJSON_GetObjectItem(json,"TinDL");
            Coach_Data.TinDL = object->valueint;
            
            object = cJSON_GetObjectItem(json,"TXD");
            Coach_Data.LXD = object->valueint;
            
            object = cJSON_GetObjectItem(json,"Bright");
            Coach_Data.Bright= object->valueint;
            Coach_Data.Bright = Coach_Data.Bright + 5 ;
            Coach_Data.Bright = (Coach_Data.Bright/10)*10;
            bright = Coach_Data.Bright * GENERAL_TIM_Period /100;
            
            object = cJSON_GetObjectItem(json,"SpeedM1");
            Coach_Data.SpeedM1= object->valueint;
            Coach_Data.SpeedM1 = Coach_Data.SpeedM1 + 5 ;
            Coach_Data.SpeedM1 = (Coach_Data.SpeedM1/10)*10; 
            speedM1 = Coach_Data.SpeedM1 * GENERAL_TIM_Period /100;
            
            object = cJSON_GetObjectItem(json,"SpeedM1");
            Coach_Data.SpeedM2= object->valueint;
            Coach_Data.SpeedM2 = Coach_Data.SpeedM2 + 5 ;
            Coach_Data.SpeedM2 = (Coach_Data.SpeedM2/10)*10;
            speedM2 = Coach_Data.SpeedM2 * GENERAL_TIM_Period /100;
        }
        r_event=xEventGroupWaitBits(Event_Handle,RFID_EVENT,pdTRUE,pdTRUE,10);
        if((r_event&RFID_EVENT) == RFID_EVENT)
        {
            sprintf(dispBuff,"{\"VID\":\"202100\",\"PID\":\"%s\",\"Tin\":\"%d\",\"Tout\":%d,\"LXin\":%d,\"VStatus\":\"normal\",}",\
            Coach_Data.PID,Coach_Data.Tin,Coach_Data.Tout,Coach_Data.LXin);
            macESP8266_Usart("%s\r\n",dispBuff);
        }
        vTaskDelay(3000);
    }
}
/***********************************************************************
  * @ 函数名  ： BSP_Init
  * @ 功能说明： 板级外设初始化，所有板子上的初始化均可放在这个函数里面
  * @ 参数    ：   
  * @ 返回值  ： 无
  *********************************************************************/
static void BSP_Init(void)
{
	/*
	 * STM32中断优先级分组为4，即4bit都用来表示抢占优先级，范围为：0~15
	 * 优先级分组只需要分组一次即可，以后如果有其他的任务需要用到中断，
	 * 都统一用这个优先级分组，千万不要再分组，切忌。
	 */
	NVIC_PriorityGroupConfig( NVIC_PriorityGroup_4 );
	
	/* LED 初始化 */
	LED_GPIO_Config();

	/* 串口初始化	*/
	USART_Config();
    
    /* LCD初始化	*/
	ILI9341_Init ();
    //其中0、3、5、6 模式适合从左至右显示文字，
 //不推荐使用其它模式显示文字	其它模式显示文字会有镜像效果			
 //其中 6 模式为大部分液晶例程的默认显示方向  
    ILI9341_GramScan ( 6 );
    ILI9341_Clear(0,0,LCD_X_LENGTH,LCD_Y_LENGTH);	/* 清屏，显示全黑 */
    /* DHT11初始化	*/
	DHT11_Init ();
    
    CPU_TS_TmrInit();
    
    GENERAL_TIM_Init();
    
    Key_GPIO_Config();
    
    ADCx_Init();
    
    RC522_Init ();
    
    ESP8266_Init();
    ILI9341_DispStringLine_EN(LINE(0),"WiFi Waiting.......");
    ESP8266_StaTcpinit();                          //对ESP8266进行配置
}

/********************************END OF FILE****************************/
