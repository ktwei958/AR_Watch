/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    rtc.c
  * @brief   This file provides code for the configuration
  *          of the RTC instances.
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
#include "rtc.h"

/* USER CODE BEGIN 0 */

static uint8_t rtc_is_leap_year(uint16_t year)
{
    return ((year % 4U == 0U && year % 100U != 0U) || (year % 400U == 0U)) ? 1U : 0U;
}

static uint8_t rtc_days_in_month(uint16_t year, uint8_t month)
{
    static const uint8_t days[12] = { 31U, 28U, 31U, 30U, 31U, 30U, 31U, 31U, 30U, 31U, 30U, 31U };
    uint8_t d;

    if (month < 1U || month > 12U)
    {
        return 31U;
    }

    d = days[month - 1U];
    if (month == 2U && rtc_is_leap_year(year))
    {
        d = 29U;
    }
    return d;
}

static void rtc_convert_utc_to_beijing(const GPS_Data *gps_data, RTC_TimeTypeDef *sTime, RTC_DateTypeDef *sDate)
{
    int32_t year = gps_data->year;
    int32_t month = gps_data->month;
    int32_t day = gps_data->day;
    int32_t hour = gps_data->hour + 8;

    while (hour >= 24)
    {
        hour -= 24;
        day += 1;

        if (day > (int32_t)rtc_days_in_month((uint16_t)year, (uint8_t)month))
        {
            day = 1;
            month += 1;
            if (month > 12)
            {
                month = 1;
                year += 1;
            }
        }
    }

    sTime->Hours = (uint8_t)hour;
    sTime->Minutes = (uint8_t)gps_data->minute;
    sTime->Seconds = (uint8_t)gps_data->second;
    sTime->DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
    sTime->StoreOperation = RTC_STOREOPERATION_RESET;

    sDate->WeekDay = RTC_WEEKDAY_MONDAY;
    sDate->Month = (uint8_t)month;
    sDate->Date = (uint8_t)day;
    sDate->Year = (year >= 2000) ? (uint8_t)(year - 2000) : 0U;
}

/* USER CODE END 0 */

RTC_HandleTypeDef hrtc;

/* RTC init function */
void MX_RTC_Init(void)
{

  /* USER CODE BEGIN RTC_Init 0 */

  /* USER CODE END RTC_Init 0 */

  RTC_TimeTypeDef sTime = {0};
  RTC_DateTypeDef sDate = {0};

  /* USER CODE BEGIN RTC_Init 1 */

  /* USER CODE END RTC_Init 1 */

  /** Initialize RTC Only
  */
  hrtc.Instance = RTC;
  hrtc.Init.HourFormat = RTC_HOURFORMAT_24;
  hrtc.Init.AsynchPrediv = 127;
  hrtc.Init.SynchPrediv = 255;
  hrtc.Init.OutPut = RTC_OUTPUT_DISABLE;
  hrtc.Init.OutPutPolarity = RTC_OUTPUT_POLARITY_HIGH;
  hrtc.Init.OutPutType = RTC_OUTPUT_TYPE_OPENDRAIN;
  if (HAL_RTC_Init(&hrtc) != HAL_OK)
  {
    Error_Handler();
  }

  /* USER CODE BEGIN Check_RTC_BKUP */
  // [关键修改]：检查备份寄存器0，如果等�?0x32F2，说�?RTC 已经配置过，无需重置时间
    if (HAL_RTCEx_BKUPRead(&hrtc, RTC_BKP_DR0) == 0x32F2)
    {
      return; // RTC 已在该跑了，直接返回，保留原有时�?
    }
  /* USER CODE END Check_RTC_BKUP */

  /** Initialize RTC and set the Time and Date
  */
  sTime.Hours = 0;
  sTime.Minutes = 0;
  sTime.Seconds = 0;
  sTime.DayLightSaving = RTC_DAYLIGHTSAVING_NONE;
  sTime.StoreOperation = RTC_STOREOPERATION_RESET;
  if (HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BIN) != HAL_OK)
  {
    Error_Handler();
  }
  sDate.WeekDay = RTC_WEEKDAY_MONDAY;
  sDate.Month = RTC_MONTH_JANUARY;
  sDate.Date = 1;
  sDate.Year = 0;

  if (HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BIN) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN RTC_Init 2 */
  // 首次初始化后，写入标记，防止下次复位重置时间
    HAL_RTCEx_BKUPWrite(&hrtc, RTC_BKP_DR0, 0x32F2);
  /* USER CODE END RTC_Init 2 */

}

void HAL_RTC_MspInit(RTC_HandleTypeDef* rtcHandle)
{

  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};
  if(rtcHandle->Instance==RTC)
  {
  /* USER CODE BEGIN RTC_MspInit 0 */

  /* USER CODE END RTC_MspInit 0 */

  /** Initializes the peripherals clock
  */
    PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_RTC;
    PeriphClkInitStruct.RTCClockSelection = RCC_RTCCLKSOURCE_LSE;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
    {
      Error_Handler();
    }

    /* RTC clock enable */
    __HAL_RCC_RTC_ENABLE();
  /* USER CODE BEGIN RTC_MspInit 1 */

  /* USER CODE END RTC_MspInit 1 */
  }
}

void HAL_RTC_MspDeInit(RTC_HandleTypeDef* rtcHandle)
{

  if(rtcHandle->Instance==RTC)
  {
  /* USER CODE BEGIN RTC_MspDeInit 0 */

  /* USER CODE END RTC_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_RTC_DISABLE();
  /* USER CODE BEGIN RTC_MspDeInit 1 */

  /* USER CODE END RTC_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */


/**
  * @brief  将合法的 GPS 北京时间写入 RTC，并标记备份寄存�?
  * @param  gps_data: 指向已转换为北京时间的结构体
  */
void RTC_SetTimeFromGPS(GPS_Data *gps_data)
{
    RTC_TimeTypeDef sTime = {0};
    RTC_DateTypeDef sDate = {0};

    if (gps_data == NULL)
    {
        return;
    }

    rtc_convert_utc_to_beijing(gps_data, &sTime, &sDate);

    if (HAL_RTC_SetTime(&hrtc, &sTime, RTC_FORMAT_BIN) != HAL_OK)
    {
        return;
    }

    if (HAL_RTC_SetDate(&hrtc, &sDate, RTC_FORMAT_BIN) != HAL_OK)
    {
        return;
    }

    HAL_RTCEx_BKUPWrite(&hrtc, RTC_BKP_DR0, 0x32F2);
}
/**
  * @brief  �?RTC 读取时间�?LVGL 或其他模块使�?
  * @param  time_data: 输出参数，填充当前时�?
  */
void RTC_GetTime(Time_Data *time_data)
{
    RTC_TimeTypeDef sTime = {0};
    RTC_DateTypeDef sDate = {0};

    // 必须先读 Time 再读 Date (影子寄存器锁定机�?
    HAL_RTC_GetTime(&hrtc, &sTime, RTC_FORMAT_BIN);
    HAL_RTC_GetDate(&hrtc, &sDate, RTC_FORMAT_BIN);

    time_data->hour   = sTime.Hours;
    time_data->minute = sTime.Minutes;
    time_data->second = sTime.Seconds;

    time_data->year   = 2000 + sDate.Year;
    time_data->month  = sDate.Month;
    time_data->day    = sDate.Date;

    // 标记为有效，�?UI 判断
    time_data->valid  = 1;
}


// 静态变量：记录计时起点和初始化状�?
static Time_Data g_start_time = {0};
static uint8_t g_is_initialized = 0;

void RTC_ResetCumulativeTime(void)
{
    Time_Data zero = {0};
    g_start_time = zero;
    g_is_initialized = 0;
}

// 内部辅助：判断闰�?
static int is_leap(int16_t year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

// 内部辅助：将 Time_Data 转换为自 1970 年起的总秒�?
static uint64_t calculate_total_seconds(Time_Data *t) {
    if (!t->valid) return 0;

    const int days_in_month[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    uint64_t total_days = 0;

    // 1. 计算年份贡献的天�?
    for (int y = 1970; y < t->year; y++) {
        total_days += (is_leap(y) ? 366 : 365);
    }

    // 2. 计算月份贡献的天�?
    for (int m = 1; m < t->month; m++) {
        total_days += days_in_month[m - 1];
        if (m == 2 && is_leap(t->year)) total_days += 1;
    }

    // 3. 加上当月天数（减1是因为当天还没过完）
    total_days += (t->day - 1);

    // 4. 转换为总秒�?
    return (total_days * 86400ULL) +
           (t->hour * 3600ULL) +
           (t->minute * 60ULL) +
           (t->second);
}

/**
 * @brief 实时获取累计时间
 * @return Time_Data 返回的结构体中：
 * hour: 累计小时（不�?4限制�?
 * minute: 累计分钟 (0-59)
 * second: 累计秒数 (0-59)
 * valid: 1表示成功�?表示RTC读取失败
 */
Time_Data Get_Cumulative_Time(void) {
    Time_Data now;
    Time_Data result = {0};

    // 1. 调用指定�?API 获取当前时间
    RTC_GetTime(&now);

    if (!now.valid) {
        result.valid = 0;
        return result;
    }

    // 2. 自动记录起点（仅第一次运行）
    if (!g_is_initialized) {
        g_start_time = now;
        g_is_initialized = 1;
        result.valid = 1; // 初始累计时间�?0:0:0
        return result;
    }

    // 3. 计算时间�?
    uint64_t sec_now = calculate_total_seconds(&now);
    uint64_t sec_start = calculate_total_seconds(&g_start_time);

    if (sec_now < sec_start) {
        // 处理时间异常回退的情况（例如手动改小了RTC时间�?
        result.valid = 0;
        return result;
    }

    uint64_t diff = sec_now - sec_start;

    // 4. 分解秒数�?H:M:S
    // 注意：hour �?int16_t，最大支�?32767 小时（约 3.7 年）
    result.hour   = (int16_t)(diff / 3600ULL);
    result.minute = (int16_t)((diff % 3600ULL) / 60ULL);
    result.second = (int16_t)(diff % 60ULL);

    // 清除日期相关字段，因为这是“时间段�?
    result.day = 0;
    result.month = 0;
    result.year = 0;
    result.valid = 1;

    return result;
}


/* USER CODE END 1 */

