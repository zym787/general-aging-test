#define _MAIN_H_GLOBALS_
#include "common.h"

uint8_t valveFixDflt    = 0, 
        valveFixDir     = 0,
        valvePortCnt    = 10, 
        IntDflt         = 5, 
        SpdDflt         = SPD_MIN, 
        protocalDflt    = MY_MODBUS, 
        bRdpDflt        = 0;

void ParameterInit(void)
{
  uint8 ReadBuf[8] = {0, 0, 0, 0, 0, 0, 0, 0};
  static uint8_t __bFirstInit = 0;

    /* 读取板号判断是否第一次进行初始化 */
    I2CPageRead_Nbytes(ADDR_BOARD_ID, LEN_BOARD_ID, ReadBuf);
    /* 读取默认参数 */
    if(BOARD_0 == ReadBuf[0] && BOARD_1 == ReadBuf[1])
    {
        printd("\r 读取系统参数");

        // 地址 0~63
        I2CPageRead_Nbytes(ADDR_MODULE_NUM, LEN_MODULE_NUM, &ModbusPara.mAddrs);
        printd("\r 地址:%d", ModbusPara.mAddrs);

        /* 波特率 */
        I2CPageRead_Nbytes(ADDR_BAUD, LEN_BAUD, &syspara.bdrate);
        printd("\r 波特率:%d  %s bps", syspara.bdrate, 
            (syspara.bdrate) == UART_BAUD_9600 ? "9600" : (syspara.bdrate) == UART_BAUD_19200 ? "19200" : 
            (syspara.bdrate) == UART_BAUD_38400 ? "38400" : "Error");

        // 烧机间隔
        I2CPageRead_Nbytes(ADDR_INTVL, LEN_INTVL, &intCtrl);
        printd("\r 老化间隔:%d Sec", intCtrl);

        /* 序列号 */
        I2CPageRead_Nbytes(ADDR_SN, LEN_SN, Valve.SnCode);
        printd("\r\n 序列号:");
        for(uint8_t i = 0; i < 5; ++i)
            printd(" %02X", *(Valve.SnCode + i));

        /* 减速比 */
        I2CPageRead_Nbytes(ADDR_RDC_RATE, LEN_RDC_RATE, &rdc.rate);
        switch(rdc.rate)
        {
            case RDCR_4:
                rdc.stepP1dgr = STEPS_1_DEGREE_RD04;
                rdc.stepP01dgr = STEPS_01_DEGREE_RD04;
                break;
            case RDCR_10:
                rdc.stepP1dgr = STEPS_1_DEGREE_RD10;
                rdc.stepP01dgr = STEPS_01_DEGREE_RD10;
                break;
            case RDCR_16:
                rdc.stepP1dgr = STEPS_1_DEGREE_RD16;
                rdc.stepP01dgr = STEPS_01_DEGREE_RD16;
                break;
            case RDCR_20:
                rdc.stepP1dgr = STEPS_1_DEGREE_RD16;
                rdc.stepP01dgr = STEPS_01_DEGREE_RD16;
                break;
            default:
                printd("\r 减速比参数错误,缺省写入%d", RDCR_1);
            case RDCR_1:
                rdc.rate = RDCR_1;
                rdc.stepP1dgr = STEPS_1_DEGREE_RD01;
                rdc.stepP01dgr = STEPS_01_DEGREE_RD01;
                break;
        }
        rdc.stepRound = P_ROUND;    // 单圈步数 200
        rdc.stepRound *= SCALE;     // 细分
        rdc.stepRound *= rdc.rate;  // 减速比
        printd("\r 减速比:%d 一圈步数:%d", rdc.rate, rdc.stepRound);

        // 速度
        I2CPageRead_Nbytes(ADDR_SPD, LEN_SPD, &Valve.spd);
        printd("\r 速度:%d RPM", Valve.spd);
        // 电流
        I2CPageRead_Nbytes(ADDR_CURRENT_SET, LEN_CURRENT_SET, &syspara.currentSet);
        printd("\r 电流:%d %sA", syspara.currentSet, 
            (syspara.currentSet) == I_26A ? "2.6" : (syspara.currentSet) == I_22A ? "2.2" : 
            (syspara.currentSet) == I_18A ? "1.8" : (syspara.currentSet) == I_16A ? "1.6" : "0.5");
    }
    else
    {
        __bFirstInit = 1;
        /* 锁定驱动后再写入参数 */
        VALVE_ENA = DISABLE;
        printd("\r\n 写入默认参数");
        /* 板号 */
        ReadBuf[0] = BOARD_0;
        ReadBuf[1] = BOARD_1;
        I2CPageWrite_Nbytes(ADDR_BOARD_ID, LEN_BOARD_ID, ReadBuf);
        /* 地址 1 */
        ModbusPara.mAddrs = AGS_ADDR_DEF;
        I2CPageWrite_Nbytes(ADDR_MODULE_NUM, LEN_MODULE_NUM, &ModbusPara.mAddrs);
        /* 波特率 1 9600bps */
        syspara.bdrate = 1;
        I2CPageWrite_Nbytes(ADDR_BAUD, LEN_BAUD, &syspara.bdrate);
        /* 老化间隔 5秒 */
        intCtrl = IntDflt;
        I2CPageWrite_Nbytes(ADDR_INTVL, LEN_INTVL, &intCtrl);
        /* 减速比 1 */
        rdc.rate = RDCR_1;
        I2CPageWrite_Nbytes(ADDR_RDC_RATE, LEN_RDC_RATE, &rdc.rate);
        /* 速度 */
        Valve.spd = 15;
        I2CPageWrite_Nbytes(ADDR_SPD, LEN_SPD, &Valve.spd);
        // 电流设置 26A
        syspara.currentSet = I_26A;
        I2CPageWrite_Nbytes(ADDR_CURRENT_SET, LEN_CURRENT_SET, &syspara.currentSet);
        // 写入参数后 锁定驱动
        VALVE_ENA = DISABLE;
        printd("\r 写入成功,请复位!!!");
        
    }
    /* 速度 */
    if(SPD_MIN > Valve.spd || SPD_MAX < Valve.spd)
    {
        Valve.spd = SPD_MIN;
        printd("\r 速度超限，重写为%d RPM", Valve.spd);
    }
    speed[AXIS_VALVE] = 100;
    accel[AXIS_VALVE] = 100;
    decel[AXIS_VALVE] = 200;
    speed[AXIS_VALVE] *= (Valve.spd);
    speed[AXIS_VALVE] *= (rdc.rate);
    accel[AXIS_VALVE] *= (Valve.spd);
    accel[AXIS_VALVE] *= (rdc.rate);
    decel[AXIS_VALVE] *= (Valve.spd);
    decel[AXIS_VALVE] *= (rdc.rate);

    ISET(syspara.currentSet);

    VALVE_ENA = DISABLE;
    Valve.ErrBlinkTime = NORMAL_BLINK;
    Valve.passByOne = 0;

    syspara.burnCnt = 0;    // 清空单次开机老化次数
    syspara.resetFlag = false;  // 复位标志位0

    /// 是否是第一次初始化
    if (0 == __bFirstInit)
    {
    }
}

/*
    GPIO初始化
*/
void GPIOInit(void)
{
    // FB OUT
    GPIOB->CRH &= (GPIO_Crh_P13);
    GPIOB->CRH |= (GPIO_Mode_Out_PP_50MHz_P13);
    GPIOB->ODR |= (GPIO_Pin_13);
    // KEY IN
    GPIOB->CRL &= (GPIO_Crl_P5);
    GPIOB->CRL |= (GPIO_Mode_IN_PU_PD_P5);

    RCC->APB2ENR |= (RCC_APB2Periph_GPIOB);
    GPIOB->CRL &= (GPIO_Crl_P1);
    GPIOB->CRL |= (GPIO_Mode_Out_PP_50MHz_P1);
    RX_EN();			                        // 开机为接收模式
}


void ErrBlink(void)
{
    /* 设置led闪烁间隔 */
    if(timerPara.timeOut > Valve.ErrBlinkTime)
    {
        timerPara.timeOut = 0;
        LED_WORK = !LED_WORK;
    }
}


void everySecDo(void)
{
    static uint16_t secCnt_1s = 0;
    static uint8_t pauseFlag = 0;
    // int32_t tpFloat = rdc.stepRound*3;
    if (0 == MotionStatus[AXIS_VALVE] && true == syspara.bCountLastTime)
    {
        syspara.bCountLastTime = false;
        printd("\r\n > 运行时间:%d ms", syspara.lastTime);
    }
    // 每100ms检测一次
    if (timerPara.sec > 100)
    {
        timerPara.sec = 0;
        ++secCnt_1s;
        if (0 == MotionStatus[AXIS_VALVE])
        {
            Valve.status = VALVE_RUN_END;
        }
        else
        {
            Valve.status = VALVE_RUNNING;
        }

        ///1秒执行一次
        if (10 == secCnt_1s)
        {
            secCnt_1s = 0;
            if (Valve.status == VALVE_RUN_END)
            {
                VALVE_ENA = DISABLE;
            }
            if (syspara.resetFlag == true)
            {
                syspara.resetFlag = false;
                System_Reset();
            }
        }

        // if (Valve.moveFlag)
        // {
        //     Valve.status = VALVE_RUNNING;
        //     (Valve.dir == CCW) ? (tpFloat *= -1) : (tpFloat);
        //     AxisMoveRel(AXIS_VALVE, tpFloat, accel[AXIS_VALVE] * 2, decel[AXIS_VALVE] * 2, speed[AXIS_VALVE]);
        //     VALVE_ENA = ENABLE;
        // }
        // else
        // {
        //     srd[AXIS_VALVE].accel_count = -1;
        //     srd[AXIS_VALVE].run_state = DECEL;
        //     Valve.status = VALVE_RUN_END;
        //     VALVE_ENA = DISABLE;
        // }
    }
}

/*

*/
int main(void)
{
    Valve.status = VALVE_INITING;
    Stm32_Clock_Init(9); /* 系统时钟设置 */
    delay_init(72);      /* 延时初始化 */
    JTAG_Set(JTAG_SWD_DISABLE);
    delay_ms(100);
    Usart1_Init(72, 115200); /* 串口初始化为115200 */
    iic_INIT();
    TIM2_Init(999, 71);   /* 10Khz的计数频率 */
    TIM4_Init(65535, 35); /* X轴脉冲定时器 */
    GPIOInit();
    bsp_Init();
    delay_ms(100);
    BootInterface();

    printd("\r\n Version:%s(%08X)  Time: %s %s \
            \r\n Description:%s  %s \
            \r\n PCB:%s  %s \r\n",
           AT_VERSION_STRING, AGING_TEST_VERSION, __DATE__, __TIME__,
           DESCRIPTION, CONTROL,
           PCB_VR, HARDWARE_DESCRIPTION);

    ModbusInit(); // AGS协议

    ParameterInit();

    Valve.status = VALVE_RUN_END;   /* 初始化完成 */

    while (1)
    {
        ModbusProces();
        everySecDo();
        // DebugOut();
        ErrBlink();
    }
}

void DebugOut(void)
{
    if (timerPara.timeDbg > SEC * 5)
    {
        timerPara.timeDbg = 0;
        dbg_printf("\r\n 状态:0x%02x,方向:%d", Valve.status, srd[0].dir);
    }
}
