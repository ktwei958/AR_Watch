/*
 * app_delay_timer.c
 *
 *  Created on: Feb 3, 2026
 *      Author: wkt98
 */



#include "app_delay_timer.h"
#include "FreeRTOS.h"
#include "timers.h"

/* ================= 私有变量 ================= */

// FreeRTOS 软件定时器句柄
static TimerHandle_t xDelayTimerHandle = NULL;

// 保存用户注册的回调函数
static DelayTask_Callback_t pUserCallback = NULL;

/* ================= 私有函数声明 ================= */

// 定时器超时后的内部处理函数
static void vDelayTimerCallback(TimerHandle_t xTimer);

/* ================= 接口实现 ================= */

bool App_DelayTimer_Init(void)
{
    if (xDelayTimerHandle != NULL) {
        return true; // 避免重复创建
    }

    /* 创建软件定时器
     * 名字: "DelayTimer"
     * 周期: 初始默认 10000 tick (启动时会被动态覆盖)
     * 模式: pdFALSE (单次触发，非自动重载)
     * ID:   NULL (未使用 ID 号)
     * 回调: vDelayTimerCallback
     */
    xDelayTimerHandle = xTimerCreate("DelayTimer",
                                     pdMS_TO_TICKS(10000),
                                     pdFALSE,
                                     NULL,
                                     vDelayTimerCallback);

    return (xDelayTimerHandle != NULL);
}

void App_DelayTimer_RegisterCallback(DelayTask_Callback_t callback)
{
    pUserCallback = callback;
}

DelayStatus_t App_DelayTimer_Start(uint32_t minutes)
{
    // 1. 合法性校验：参数必须为非负整数且大于0
    if (minutes == 0) {
        return DELAY_ERR_PARAM;
    }

    if (xDelayTimerHandle == NULL) {
        return DELAY_ERR_RESOURCE;
    }

    /* 2. 时间换算
     * 逻辑：Minutes -> Milliseconds -> Ticks
     * 假设 configTICK_RATE_HZ 为 1000 (1ms/tick)，则直接转换。
     * 使用 uint64_t 避免中间乘法溢出 (30min = 1,800,000ms，uint32足够，但习惯性防溢出)
     */
    //uint32_t period_ms = minutes * 60UL * 1000UL;
    uint32_t period_ms = minutes  * 1000UL;
    TickType_t period_ticks = pdMS_TO_TICKS(period_ms);

    // 再次校验 tick 是否有效（防止 tick 为 0）
    if (period_ticks == 0) {
        period_ticks = 1;
    }

    /* 3. 修改周期并启动
     * xTimerChangePeriod 会自动重置定时器并启动它。
     * 最后一个参数 100 是阻塞等待命令队列的时间，单位 tick
     */
    if (xTimerChangePeriod(xDelayTimerHandle, period_ticks, 100) != pdPASS) {
        return DELAY_ERR_BUSY;
    }

    return DELAY_OK;
}

void App_DelayTimer_Stop(void)
{
    if (xDelayTimerHandle != NULL) {
        // 停止定时器
        xTimerStop(xDelayTimerHandle, 100);
    }
}

/* ================= 内部回调实现 ================= */

static void vDelayTimerCallback(TimerHandle_t xTimer)
{
    // 触发用户注册的回调
    if (pUserCallback != NULL) {
        /* 注意：此处执行时间需严格控制在 10ms 以内
           不要在此处进行 Flash 擦写、长延时或繁重计算 */
        pUserCallback();
    }
}
