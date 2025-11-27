/**
 * @file      : bsp.c
 * @brief     :
 *
 * @version   : 1.0
 * @author    : Drinkto
 * @date      : Nov 26, 2025
 *
 * @changelog:
 * | Date | version | Author | Description |
 * | --- | --- | --- | --- |
 * | Nov 26, 2025 | 1.0 | Drinkto | xxx |
 */

#include "common.h"

void bsp_Init(void)
{

    motor_Init();
}

// 软件复位函数
void System_Reset(void)
{
    VALVE_ENA = DISABLE;    /* 锁定电机 */
    __set_FAULTMASK(1); // 关闭所有中断
    NVIC_SystemReset(); // 进行软件复位
}
