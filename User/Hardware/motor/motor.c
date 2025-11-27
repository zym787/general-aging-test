/**
 * @file      : motor.c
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

/**
 * @brief     : 初始化电机驱动端口
 */
void motor_PortInit(void)
{
    RCC->APB2ENR |= (RCC_APB2Periph_GPIOA |
                     RCC_APB2Periph_GPIOB |
                     RCC_APB2Periph_GPIOC);

#ifdef A12_909
    /// LED PC15
    GPIOC->CRH &= (GPIO_Crh_P15);
    GPIOC->CRH |= (GPIO_Mode_Out_PP_50MHz_P15);
    /// OPT Input PA15
    GPIOA->CRH &= (GPIO_Crh_P15);
    GPIOA->CRH |= (GPIO_Mode_IN_PU_PD_P15);
    GPIOA->ODR |= (GPIO_Pin_15);
    /// ENABLE PA4  DIR PA6  STEP PA7  None PA5
    GPIOA->CRL &= (GPIO_Crl_P4 & GPIO_Crl_P6 & GPIO_Crl_P7);
    GPIOA->CRL |= (GPIO_Mode_Out_PP_50MHz_P4 |
                   GPIO_Mode_Out_PP_50MHz_P6 |
                   GPIO_Mode_Out_PP_50MHz_P7);
    /// ISET1-3 PB0 PB12 PA11
    GPIOB->CRL &= (GPIO_Crl_P0);
    GPIOB->CRL |= (GPIO_Mode_IN_PU_PD_P0);
    GPIOB->ODR |= (GPIO_Pin_0);
    GPIOB->CRH &= (GPIO_Crh_P12);
    GPIOB->CRH |= (GPIO_Mode_IN_PU_PD_P12);
    GPIOB->ODR |= (GPIO_Pin_12);
    GPIOA->CRH &= (GPIO_Crh_P11);
    GPIOA->CRH |= (GPIO_Mode_IN_PU_PD_P11);
    GPIOA->ODR |= (GPIO_Pin_11);
#endif
#ifdef A12_906
    /// LED PC14
    GPIOC->CRH &= (GPIO_Crh_P14);
    GPIOC->CRH |= (GPIO_Mode_Out_PP_50MHz_P14);
    /// OPT Input PA15
    GPIOC->CRH &= (GPIO_Crh_P15);
    GPIOC->CRH |= (GPIO_Mode_IN_PU_PD_P15);
    GPIOC->ODR |= (GPIO_Pin_15);
    /// DIR PA4  STEP PA5  ENABLE PA6  RSTMT PA7
    GPIOA->CRL &= (GPIO_Crl_P4 & GPIO_Crl_P5 & GPIO_Crl_P6 & GPIO_Crl_P7);
    GPIOA->CRL |= (GPIO_Mode_Out_PP_50MHz_P4 |
                   GPIO_Mode_Out_PP_50MHz_P5 |
                   GPIO_Mode_Out_PP_50MHz_P6 |
                   GPIO_Mode_Out_PP_50MHz_P7);
    /// ISET1-3 PB12 PB0 PA11
    GPIOB->CRH &= (GPIO_Crh_P12);
    GPIOB->CRH |= (GPIO_Mode_IN_PU_PD_P12);
    GPIOB->ODR |= (GPIO_Pin_12);
    GPIOB->CRL &= (GPIO_Crl_P0);
    GPIOB->CRL |= (GPIO_Mode_IN_PU_PD_P0);
    GPIOB->ODR |= (GPIO_Pin_0);
    GPIOA->CRH &= (GPIO_Crh_P11);
    GPIOA->CRH |= (GPIO_Mode_IN_PU_PD_P11);
    GPIOA->ODR |= (GPIO_Pin_11);
#endif
}

/**
 * @brief     : 初始化电机
 */
void motor_Init(void)
{
    motor_PortInit();                       /* 初始化电机驱动端口 */

    VALVE_RST = 0;
    delay_ms(10);
    VALVE_RST = 1;

    /// 初始化电机驱动库
    srd[AXXN].signalDIR = &VALVE_DIR;       /* 方向引脚 */
    srd[AXXN].signalCLK = &VALVE_CLK;       /* 时钟引脚 */
    srd[AXXN].signalCCR1 = &TIM4->CCR1;     /* 定时器4为驱动库时钟基准 */
    srd[AXXN].signalARR = &TIM4->ARR;
    srd[AXXN].signalCR1 = &TIM4->CR1;

    srd[AXIS_VALVE].SearchOrg = ValveLimitDetect; /* 搜索原点函数 */
    srd[AXIS_VALVE].bEmgStop = NULL;              /* 紧急停止函数 */
}
