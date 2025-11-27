/**
 * @file      : bsp.h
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

#ifndef __BSP_H__
#define __BSP_H__

/// 调试printd  屏蔽DEBUG时无效
#ifdef DEBUG
#define dbg_printf(fmt, ...) printf(fmt, ##__VA_ARGS__)
#else
#define dbg_printf(...)
#endif

void bsp_Init(void);
void System_Reset(void);

#endif // !__BSP_H__
