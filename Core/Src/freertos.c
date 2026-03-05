/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * File Name          : freertos.c
 * Description        : Code for freertos applications
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2025 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "semphr.h"
#include "rtc.h"
#include "ff.h"
#include "fatfs.h"
#include "GPS.h"
#include "gh_demo.h"
#include "testPage.h"
#include "APP.h"
#include "kml_parse_v2.h"
#include "app_delay_timer.h"


// ★新增：包含BLE KML任务相关的头文件
#include "../../Drivers/BSP/inc/kml_utils.h"
#include <string.h>
#include <stdio.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

extern StreamBufferHandle_t kml_stream_buf;
extern SemaphoreHandle_t kml_file_sem;
extern FIL SDFile;  // SDFile在fatfs.c中定义，这里声明为外部变量
extern FATFS SDFatFS;  // FatFS文件系统对象

// SD卡文件操作相关全局变量（声明为volatile确保中断中能正确读取）
volatile uint8_t sd_file_opened = 0;        // SD文件打开标志
volatile uint8_t kml_transfer_active = 0;   // KML传输激活标志

// 外部数据缓冲区变量声明（在usart.c中定义）
extern volatile uint8_t transfer_complete;



GPS_Data GPS_data_share; //别的任务可以拿到的GPS数据

GPS_Data GPS_data;
uint8_t buf[GPS_UART_BUF_SIZE];
uint8_t gps_data_change;


#define CALIB_INTERVAL_MS      (30 * 1000) // 30秒校准一次
#define CHECK_INTERVAL_MS      (1000)      // GPS无效时，每秒检查一次
#define GPS_WAIT_TIMEOUT_MS    100         // 获取锁的超时时间

/* USER CODE END Variables */
/* Definitions for TaskMain */
osThreadId_t TaskMainHandle;
const osThreadAttr_t TaskMain_attributes = {
  .name = "TaskMain",
  .stack_size = 4096 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for GPS_Task */
osThreadId_t GPS_TaskHandle;
const osThreadAttr_t GPS_Task_attributes = {
  .name = "GPS_Task",
  .stack_size = 1024 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for HR_Task */
osThreadId_t HR_TaskHandle;
const osThreadAttr_t HR_Task_attributes = {
  .name = "HR_Task",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for myRTCCalibTask */
osThreadId_t myRTCCalibTaskHandle;
const osThreadAttr_t myRTCCalibTask_attributes = {
  .name = "myRTCCalibTask",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

osThreadId_t BLE_KML_TaskHandle;
const osThreadAttr_t BLE_KML_Task_attributes = {
  .name = "BLE_KML_Task",
  .stack_size = 2048 * 4,  // 足够处理文件操作的栈大小
  .priority = (osPriority_t) osPriorityNormal,
};
void StartBLEKMLTask(void *argument);


/* 用户自定义的超时处理逻辑 */
void MyTimeoutHandler(void)
{
	HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
	App_DelayTimer_Start(5);
}


/**
 * @brief 简单的合法性校验，防止脏数据污染 RTC
 */
static uint8_t Is_GPS_Time_Valid(GPS_Data *gps)
{
    // 基础范围校验
    if (gps->year < 2025 || gps->year > 2040) return 0; // 根据项目寿命调整年份范围
    if (gps->month == 0 || gps->month > 12) return 0;
    if (gps->day == 0 || gps->day > 31) return 0;
    if (gps->hour > 23 || gps->minute > 59 || gps->second > 59) return 0;
    return 1;
}


/* USER CODE END FunctionPrototypes */

void StartTaskMain(void *argument);
void StartGPSTask(void *argument);
void StartTaskHR(void *argument);
void StartRTCCalibTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* Hook prototypes */
void vApplicationTickHook(void);

/* USER CODE BEGIN 3 */
void vApplicationTickHook(void) {

	lv_tick_inc(1);

	/* This function will be called by each tick interrupt if
	 configUSE_TICK_HOOK is set to 1 in FreeRTOSConfig.h. User code can be
	 added here, but the tick hook is called from an interrupt context, so
	 code must not attempt to block, and only the interrupt safe FreeRTOS API
	 functions can be used (those that end in FromISR()). */
}
/* USER CODE END 3 */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
	/* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
	/* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
	/* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
	/* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of TaskMain */
  TaskMainHandle = osThreadNew(StartTaskMain, NULL, &TaskMain_attributes);

  /* creation of GPS_Task */
  GPS_TaskHandle = osThreadNew(StartGPSTask, NULL, &GPS_Task_attributes);

  /* creation of HR_Task */
  HR_TaskHandle = osThreadNew(StartTaskHR, NULL, &HR_Task_attributes);

  /* creation of myRTCCalibTask */
  myRTCCalibTaskHandle = osThreadNew(StartRTCCalibTask, NULL, &myRTCCalibTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  // ★新增：创建BLE KML任务
   BLE_KML_TaskHandle = osThreadNew(StartBLEKMLTask, NULL, &BLE_KML_Task_attributes);
	/* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
	/* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartTaskMain */
/**
 * @brief  Function implementing the TaskMain thread.
 * @param  argument: Not used
 * @retval None
 */
/* USER CODE END Header_StartTaskMain */
void StartTaskMain(void *argument)
{
  /* USER CODE BEGIN StartTaskMain */
	lv_init();
	lv_port_init();

	App_Init();
//	update_gps_display(lv_scr_act(), &GPS_data_share);
	/* Infinite loop */
	for (;;) {
/*
		if (xSemaphoreTake(gps_mutex, pdMS_TO_TICKS(100)) == pdTRUE) {

			if(gps_data_change == 1){
				gps_data_change = 0;
				update_gps_display(lv_scr_act(), &GPS_data_share);
			}
			// 释放互斥锁（必须执行，否则其他任务会阻塞）
			xSemaphoreGive(gps_mutex);
		}
		*/

//		update_rtcTime_display();
		lv_timer_handler();
		vTaskDelay(pdMS_TO_TICKS(5));
	}
  /* USER CODE END StartTaskMain */
}

/* USER CODE BEGIN Header_StartGPSTask */
/**
 * @brief Function implementing the GPS_Task thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_StartGPSTask */
void StartGPSTask(void *argument)
{
  /* USER CODE BEGIN StartGPSTask */

	GPS_Init();
	gps_data_change = 0;
	/* Infinite loop */
	for (;;) {
		if (UART_ReadFrame(buf) == 1) {

			if (GPS_Parse((const char*) buf, &GPS_data) == 1) {
				if (xSemaphoreTake(gps_mutex, pdMS_TO_TICKS(500)) == pdTRUE) {
					// 安全写入全局结构体
					memcpy(&GPS_data_share, &GPS_data, sizeof(GPS_Data));
					//GPS_data_share = GPS_data;
					gps_data_change = 1;
					// 释放互斥锁（必须执行，否则其他任务会阻塞）
					xSemaphoreGive(gps_mutex);
				}
			}
		}
		vTaskDelay(pdMS_TO_TICKS(100));
	}

  /* USER CODE END StartGPSTask */
}

/* USER CODE BEGIN Header_StartTaskHR */
/**
 * @brief Function implementing the HR_Task thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_StartTaskHR */
void StartTaskHR(void *argument)
{
  /* USER CODE BEGIN StartTaskHR */
//	while(Gh3x2xDemoInit()!=GH3X2X_RET_OK);
//	App_DelayTimer_Init();
//	App_DelayTimer_RegisterCallback(MyTimeoutHandler);
//	App_DelayTimer_Start(5);
	/* Infinite loop */
	for (;;) {
		HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
		vTaskDelay(pdMS_TO_TICKS(1000));
	}
  /* USER CODE END StartTaskHR */
}

/* USER CODE BEGIN Header_StartRTCCalibTask */
/**
* @brief Function implementing the myRTCCalibTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartRTCCalibTask */
void StartRTCCalibTask(void *argument)
{
  /* USER CODE BEGIN StartRTCCalibTask */
	TickType_t xLastWakeTime;
	    const TickType_t xCalibFrequency = pdMS_TO_TICKS(CALIB_INTERVAL_MS);
	    const TickType_t xCheckFrequency = pdMS_TO_TICKS(CHECK_INTERVAL_MS);

	    GPS_Data temp_gps_data;
	    uint8_t should_calibrate = 0;

	    // 初始化 Loop 时间
	    xLastWakeTime = xTaskGetTickCount();

	    for(;;)
	    {
	        should_calibrate = 0;

	        // 1. 尝试获取 GPS 数据锁
	        if (xSemaphoreTake(gps_mutex, pdMS_TO_TICKS(GPS_WAIT_TIMEOUT_MS)) == pdTRUE)
	        {
	            // 2. 检查 GPS 状态位
	            // status='A' (定位有效), valid=1 (解析成功)
	            if (GPS_data_share.status == 'A' && GPS_data_share.valid == 1)
	            {
	                // 拷贝数据到本地，尽快释放锁
	            	memcpy(&temp_gps_data, &GPS_data_share, sizeof(GPS_Data));
	                should_calibrate = 1;
	            }
	            xSemaphoreGive(gps_mutex);
	        }

	        // 3. 执行校准逻辑 (在锁外进行)
	        if (should_calibrate)
	        {
	            // 二次校验：数据是否在合理范围内
	            if (Is_GPS_Time_Valid(&temp_gps_data))
	            {
	                // *** 核心操作：写入 RTC ***
	                RTC_SetTimeFromGPS(&temp_gps_data);

	                // 校准成功，进入长睡眠 (30秒)
	                vTaskDelayUntil(&xLastWakeTime, xCalibFrequency);
	            }
	            else
	            {
	                // 数据虽然状态有效，但数值离谱，视为无效，短睡眠重试
	                vTaskDelayUntil(&xLastWakeTime, xCheckFrequency);
	            }
	        }
	        else
	        {
	            // GPS 还没定位成功，每秒检查一次，直到成功为止
	            vTaskDelayUntil(&xLastWakeTime, xCheckFrequency);
	        }
	    }
  /* USER CODE END StartRTCCalibTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
// ★流式写入：BLE KML 任务 - 从串口接收数据并流式写入SD卡
/* USER CODE BEGIN Header_StartBLEKMLTask */
/**
 * @brief Function implementing the BLE_KML_Task thread.
 * @param argument: Not used
 * @retval None
 */
/* USER CODE END Header_StartBLEKMLTask */
void StartBLEKMLTask(void *argument)
{
  /* USER CODE BEGIN StartBLEKMLTask */
  const char* compressed_file = "0:/kml/compressed_kml.bin";  // 存储压缩数据

  // 调用封装的BLE KML任务主函数
  kml_ble_task_main(compressed_file, &sd_file_opened, &kml_transfer_active, &transfer_complete);

  /* USER CODE END StartBLEKMLTask */
}
/* USER CODE END Application */

