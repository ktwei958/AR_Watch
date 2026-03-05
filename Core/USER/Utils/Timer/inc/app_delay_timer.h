/*
 * app_delay_timer.h
 *
 *  Created on: Feb 3, 2026
 *      Author: wkt98
 */

#ifndef USER_UTILS_TIMER_APP_DELAY_TIMER_H_
#define USER_UTILS_TIMER_APP_DELAY_TIMER_H_

#ifdef __cplusplus
extern "C" {
#endif


#include <stdint.h>
#include <stdbool.h>

/* ================= 类型定义 ================= */

/**
 * @brief 定义回调函数指针类型
 * 注意：回调函数在 FreeRTOS 定时器守护任务（Daemon Task）中运行，
 * 必须短小精悍（建议 <10ms），严禁调用任何阻塞操作（如 vTaskDelay）。
 */
typedef void (*DelayTask_Callback_t)(void);

/* ================= 错误码定义 ================= */
typedef enum {
    DELAY_OK = 0,
    DELAY_ERR_PARAM,      // 参数错误（如时间为0）
    DELAY_ERR_RESOURCE,   // 资源错误（定时器未创建或内存不足）
    DELAY_ERR_BUSY        // 定时器指令发送失败
} DelayStatus_t;

/* ================= 函数声明 ================= */

/**
 * @brief 初始化延时模块（创建软件定时器）
 * @return true 初始化成功, false 失败
 */
bool App_DelayTimer_Init(void);

/**
 * @brief 注册超时后的回调函数
 * @param callback 目标函数指针
 */
void App_DelayTimer_RegisterCallback(DelayTask_Callback_t callback);

/**
 * @brief 启动延时任务
 * @param minutes 延时时间（单位：分钟），必须 > 0
 * @return DELAY_OK 成功，其他为错误码
 */
DelayStatus_t App_DelayTimer_Start(uint32_t minutes);

/**
 * @brief 取消/停止当前延时任务
 */
void App_DelayTimer_Stop(void);

#ifdef __cplusplus
}
#endif

#endif /* USER_UTILS_TIMER_APP_DELAY_TIMER_H_ */
