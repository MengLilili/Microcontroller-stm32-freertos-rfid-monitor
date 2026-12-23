# FreeRTOS 仓储环境与射频终端 · FreeRTOS storage telemetry and RFID terminal

[中文](#中文) · [English](#english)　`2021 / 10-FreeRTOS+液晶显示+温度+按键+RFID+WIFI · K170`

## 中文

随附说明见 [readme.txt](Doc/readme.txt)

KEY_Task、DHT11_Task、RFID_Task 和 ESP8266_Task 分别处理按键、双路采集、射频卡与无线通信。用模拟卡号比较 Tin、Tout 和 LXin 变化时的状态上报。

### 工程与硬件

- 目标芯片  `STM32F103ZE`
- 开发工具  Keil MDK-Arm · `Fire_FreeRTOS`
- 工程文件  [Fire\_FreeRTOS.uvprojx](Project/RVMDK%EF%BC%88uv5%EF%BC%89/Fire_FreeRTOS.uvprojx)
- 源码入口  [main.c](User/main.c)
- 相关源码  [bsp\_esp8266.c](User/ESP8266/bsp_esp8266.c) · [bsp\_esp8266\_test.c](User/ESP8266/bsp_esp8266_test.c) · [bsp\_key.c](User/Key/bsp_key.c) · [rc522\_config.c](User/RC522/rc522_config.c) · [rc522\_function.c](User/RC522/rc522_function.c) · [bsp\_adc.c](User/adc/bsp_adc.c) · [cJSON.c](User/cJSON/cJSON.c) · [bsp\_dht11.c](User/dht11/bsp_dht11.c) · [bsp\_ili9341\_lcd.c](User/lcd/bsp_ili9341_lcd.c)

| 定义位置 | 引脚、外设与速率定义（节选） |
| --- | --- |
| [bsp\_esp8266.h](User/ESP8266/bsp_esp8266.h) | `macESP8266_CH_PD_PORT = GPIOG`, `macESP8266_CH_PD_PIN = GPIO_Pin_13`, `macESP8266_RST_PORT = GPIOG`, `macESP8266_RST_PIN = GPIO_Pin_14`, `macESP8266_USART_BAUD_RATE = 115200`, `macESP8266_USARTx = USART3`, `macESP8266_USART_TX_PORT = GPIOB`, `macESP8266_USART_TX_PIN = GPIO_Pin_10`, `macESP8266_USART_RX_PORT = GPIOB`, `macESP8266_USART_RX_PIN = GPIO_Pin_11` |
| [bsp\_beep.h](User/beep/bsp_beep.h) | `BEEP_GPIO_PORT = GPIOC`, `BEEP_GPIO_PIN = GPIO_Pin_0` |
| [bsp\_dht11.h](User/dht11/bsp_dht11.h) | `DHT11_Dout1_GPIO_PORT = GPIOD`, `DHT11_Dout1_GPIO_PIN = GPIO_Pin_6`, `DHT11_Dout2_GPIO_PORT = GPIOG`, `DHT11_Dout2_GPIO_PIN = GPIO_Pin_0` |
| [bsp\_led.h](User/led/bsp_led.h) | `LED1_GPIO_PORT = GPIOC`, `LED1_GPIO_PIN = GPIO_Pin_8`, `LED2_GPIO_PORT = GPIOC`, `LED2_GPIO_PIN = GPIO_Pin_9`, `LED3_GPIO_PORT = GPIOC`, `LED3_GPIO_PIN = GPIO_Pin_12`, `LED4_GPIO_PORT = GPIOC`, `LED4_GPIO_PIN = GPIO_Pin_7`, `LED5_GPIO_PORT = GPIOG`, `LED5_GPIO_PIN = GPIO_Pin_10`, `LED6_GPIO_PORT = GPIOF`, `LED6_GPIO_PIN = GPIO_Pin_2` |
| [bsp\_usart.h](User/usart/bsp_usart.h) | `DEBUG_USARTx = USART1`, `DEBUG_USART_BAUDRATE = 115200`, `DEBUG_USART_TX_GPIO_PORT = GPIOA`, `DEBUG_USART_TX_GPIO_PIN = GPIO_Pin_9`, `DEBUG_USART_RX_GPIO_PORT = GPIOA`, `DEBUG_USART_RX_GPIO_PIN = GPIO_Pin_10` |

以上是当前文件中的定义。板上接线和实际启用的通道还取决于目标配置及条件编译。

### 代码导读

- 入口调用节选  `BSP_Init` → `xTaskCreate` → `vTaskStartScheduler`
- 文件中的其他函数与调用  `AppTaskCreate` · `KEY_Task` · `DHT11_Task` · `RFID_Task` · `ESP8266_Task` · `taskENTER_CRITICAL` · `vTaskDelete` · `taskEXIT_CRITICAL` · `Key4X4_Scan` · `LEDM`
- 报文字段或状态字样  `TinDH` · `TinDL` · `TXD` · `Bright` · `SpeedM1` · `VID` · `PID` · `Tin` · `Tout` · `LXin`

### 编译与验证

打开上方工程文件，在 µVision 中核对器件、时钟和头文件搜索路径。选择原目标，执行 `Rebuild all target files`，先查看构建日志。 如需下载，先确认板型、调试器和 Flash 算法与原工程一致。

从任务创建到调度器启动逐步跟踪，记录各任务第一次运行的顺序。触发一个输入后观察其他任务是否继续运行。

### 版本与限制

- 与 `2021 / 9-FreeRTOS+液晶显示+温度+按键+RFID+WIFI` 对照，入口文件内容有变化，部分初始化和调用名称沿用前版。
- 保留竞赛阶段原目录和厂商驱动。公开前区分题目框架、配套例程与自己的改动。
- 网络参数位于源码或配置文件内。测试前替换为隔离环境参数，公开前逐项检查，避免泄露凭据。
- 本说明来自静态源码检查，未重新编译或烧录。

---

## English

Bundled notes are available in [readme.txt](Doc/readme.txt)

KEY_Task, DHT11_Task, RFID_Task and ESP8266_Task handle keys, dual sensing, card input and wireless traffic. Use synthetic identifiers to compare reports as Tin, Tout and LXin change.

### Project and hardware

- Device  `STM32F103ZE`
- Tools  Keil MDK-Arm · `Fire_FreeRTOS`
- Project file  [Fire\_FreeRTOS.uvprojx](Project/RVMDK%EF%BC%88uv5%EF%BC%89/Fire_FreeRTOS.uvprojx)
- Source entry  [main.c](User/main.c)
- Related files  [bsp\_esp8266.c](User/ESP8266/bsp_esp8266.c) · [bsp\_esp8266\_test.c](User/ESP8266/bsp_esp8266_test.c) · [bsp\_key.c](User/Key/bsp_key.c) · [rc522\_config.c](User/RC522/rc522_config.c) · [rc522\_function.c](User/RC522/rc522_function.c) · [bsp\_adc.c](User/adc/bsp_adc.c) · [cJSON.c](User/cJSON/cJSON.c) · [bsp\_dht11.c](User/dht11/bsp_dht11.c) · [bsp\_ili9341\_lcd.c](User/lcd/bsp_ili9341_lcd.c)

| Source | Selected pin, peripheral and rate definitions |
| --- | --- |
| [bsp\_esp8266.h](User/ESP8266/bsp_esp8266.h) | `macESP8266_CH_PD_PORT = GPIOG`, `macESP8266_CH_PD_PIN = GPIO_Pin_13`, `macESP8266_RST_PORT = GPIOG`, `macESP8266_RST_PIN = GPIO_Pin_14`, `macESP8266_USART_BAUD_RATE = 115200`, `macESP8266_USARTx = USART3`, `macESP8266_USART_TX_PORT = GPIOB`, `macESP8266_USART_TX_PIN = GPIO_Pin_10`, `macESP8266_USART_RX_PORT = GPIOB`, `macESP8266_USART_RX_PIN = GPIO_Pin_11` |
| [bsp\_beep.h](User/beep/bsp_beep.h) | `BEEP_GPIO_PORT = GPIOC`, `BEEP_GPIO_PIN = GPIO_Pin_0` |
| [bsp\_dht11.h](User/dht11/bsp_dht11.h) | `DHT11_Dout1_GPIO_PORT = GPIOD`, `DHT11_Dout1_GPIO_PIN = GPIO_Pin_6`, `DHT11_Dout2_GPIO_PORT = GPIOG`, `DHT11_Dout2_GPIO_PIN = GPIO_Pin_0` |
| [bsp\_led.h](User/led/bsp_led.h) | `LED1_GPIO_PORT = GPIOC`, `LED1_GPIO_PIN = GPIO_Pin_8`, `LED2_GPIO_PORT = GPIOC`, `LED2_GPIO_PIN = GPIO_Pin_9`, `LED3_GPIO_PORT = GPIOC`, `LED3_GPIO_PIN = GPIO_Pin_12`, `LED4_GPIO_PORT = GPIOC`, `LED4_GPIO_PIN = GPIO_Pin_7`, `LED5_GPIO_PORT = GPIOG`, `LED5_GPIO_PIN = GPIO_Pin_10`, `LED6_GPIO_PORT = GPIOF`, `LED6_GPIO_PIN = GPIO_Pin_2` |
| [bsp\_usart.h](User/usart/bsp_usart.h) | `DEBUG_USARTx = USART1`, `DEBUG_USART_BAUDRATE = 115200`, `DEBUG_USART_TX_GPIO_PORT = GPIOA`, `DEBUG_USART_TX_GPIO_PIN = GPIO_Pin_9`, `DEBUG_USART_RX_GPIO_PORT = GPIOA`, `DEBUG_USART_RX_GPIO_PIN = GPIO_Pin_10` |

These are source definitions. Confirm board wiring and active channels against the target configuration and conditional compilation.

### Code guide

- Selected calls in source order  `BSP_Init` → `xTaskCreate` → `vTaskStartScheduler`
- Other functions and calls in this file  `AppTaskCreate` · `KEY_Task` · `DHT11_Task` · `RFID_Task` · `ESP8266_Task` · `taskENTER_CRITICAL` · `vTaskDelete` · `taskEXIT_CRITICAL` · `Key4X4_Scan` · `LEDM`
- Message fields or status strings  `TinDH` · `TinDL` · `TXD` · `Bright` · `SpeedM1` · `VID` · `PID` · `Tin` · `Tout` · `LXin`

### Build and verification

Open the linked project in µVision. Check the device, clock and include paths. Select the original target, run `Rebuild all target files` and review the build log. Before downloading, match the board, debug probe and flash algorithm to the project.

Trace task creation through scheduler startup. Record each task’s first run and check that other tasks keep running after a single input.

### Revision notes and limitations

- Compared with `2021 / 9-FreeRTOS+液晶显示+温度+按键+RFID+WIFI`, entry source content differs while some setup and call names carry over.
- This snapshot retains its competition layout and vendor drivers. Identify the supplied framework and your changes before release.
- Network settings appear in source or configuration files. Use an isolated test endpoint and review embedded values before publication.
- Reviewed from source. No fresh build or hardware programming was performed.
