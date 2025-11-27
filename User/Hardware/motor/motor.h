/**
 * @file      : motor.h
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

#ifndef __MOTOR_H__
#define __MOTOR_H__

#define P_ROUND 200 /* 每圈大步数为200 */
#define AXIS_VALVE 0

/// 909电路板定义 64细分
#ifdef A12_909
/// 电路板硬件接口定义
#define LED_WORK PCout(15)
#define VALVE_OPT PAin(15)
#define VALVE_ENA PAout(4)
#define VALVE_RST PAout(5)
#define VALVE_DIR PAout(6)
#define VALVE_CLK PAout(7)
#define M_ISET_1 PBout(0)
#define M_ISET_2 PBout(12)
#define M_ISET_3 PAout(11)
/// 运动参数
#define SCALE 64                    /* 细分数为64 */
#define STEPS_1_DEGREE_RD01 (35.6)  /* 每1度需走的步数为12800/360=35.55~ */
#define STEPS_01_DEGREE_RD01 (3.6)  /* 每0.1度需走的步数为12800/3600=3.55~ */
#define STEPS_1_DEGREE_RD04 (142.2) /* 每1度需走的步数为12800/360*4=142.22~ */
#define STEPS_01_DEGREE_RD04 (14.2) /* 每0.1度需走的步数为12800/3600*4=14.22~ */
#define STEPS_1_DEGREE_RD10 (355.6) /* 每1度需走的步数为12800/360*10=355.55~ */
#define STEPS_01_DEGREE_RD10 (35.6) /* 每0.1度需走的步数为12800/3600*10=35.55~ */
#define STEPS_1_DEGREE_RD16 (568.9) /* 每1度需走的步数为12800/360*16=568.9~ */
#define STEPS_01_DEGREE_RD16 (56.9) /* 每0.1度需走的步数为12800/3600*16=56.89~ */
#endif

/// 906电路板定义 16细分
#ifdef A12_906
/// 电路板硬件接口定义
#define LED_WORK PCout(14)
#define VALVE_OPT PCin(15)
#define VALVE_ENA PAout(6)
#define VALVE_RST PAout(7)
#define VALVE_DIR PAout(4)
#define VALVE_CLK PAout(5)
#define M_ISET_1 PBout(12)
#define M_ISET_2 PBout(0)
#define M_ISET_3 PAout(11)
/// 运动参数
#define SCALE 16                    /* 细分数为16 */
#define STEPS_1_DEGREE_RD01 (8.9)   /* 每1度需走的步数为3200/360=8.88~ */
#define STEPS_01_DEGREE_RD01 (0.9)  /* 每0.1度需走的步数为3200/3600=0.9~ */
#define STEPS_1_DEGREE_RD04 (35.6)  /* 每1度需走的步数为3200/360*4=35.55~ */
#define STEPS_01_DEGREE_RD04 (3.6)  /* 每0.1度需走的步数为3200/3600*4=3.55~ */
#define STEPS_1_DEGREE_RD10 (88.9)  /* 每1度需走的步数为3200/360*10=88.89~ */
#define STEPS_01_DEGREE_RD10 (8.9)  /* 每0.1度需走的步数为3200/3600*10=8.89~ */
#define STEPS_1_DEGREE_RD16 (142.2) /* 每1度需走的步数为3200/360*16=142.22~ */
#define STEPS_01_DEGREE_RD16 (14.2) /* 每0.1度需走的步数为3200/3600*16=14.22~ */
#endif

/// 电流设置
#define ISET(val)                 \
    M_ISET_1 = (val >> 0 & 0x01); \
    M_ISET_2 = (val >> 1 & 0x01); \
    M_ISET_3 = (val >> 2 & 0x01);
#define I_26A 0x00
#define I_22A 0x01
#define I_18A 0x02
#define I_16A 0x03
#define I_05A 0x04

void motor_PortInit(void);
void motor_Init(void);

#endif // __MOTOR_H__
