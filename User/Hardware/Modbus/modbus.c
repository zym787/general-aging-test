#define _MODBUS_GLOBALS_
#include "common.h"


void ModbusInit(void)
{
    unsigned char cnt;
    RX_EN();        /* 开机为接收模式 */

    I2CPageRead_Nbytes(ADDR_BAUD, LEN_BAUD, &syspara.bdrate);
    if(UART_BAUD_38400 < syspara.bdrate)
    {
        syspara.bdrate = UART_BAUD_9600;    /* 9600 */
    }

    if(UART_BAUD_19200 == syspara.bdrate)       /* 19200 */
    {
        Usart2_Init(36, BAUD_RATE_19200);   /* UART2 19200bps */
        delay_ms(100);
        Usart3_Init(36, BAUD_RATE_19200);   /* UART2 19200bps */
        delay_ms(100);
        TIM3_Init(MODBUS_TIME_19200, 71);   // 45us--0.45ms
    }
    else if(UART_BAUD_38400 == syspara.bdrate)  /* 38400 */
    {
        Usart2_Init(36, BAUD_RATE_38400);   /* UART2 38400bps */
        delay_ms(100);
        Usart3_Init(36, BAUD_RATE_38400);   /* UART3 38400bps */
        delay_ms(100);
        TIM3_Init(MODBUS_TIME_38400, 71);
    }
    else                                        /* Default 9600 */
    {
        syspara.bdrate = UART_BAUD_9600;
        Usart2_Init(36, BAUD_RATE_9600);   /* UART2 9600bps */
        delay_ms(100);
        Usart3_Init(36, BAUD_RATE_9600);   /* UART3 9600bps */
        delay_ms(100);
        TIM3_Init(MODBUS_TIME_9600, 71);   // 45us--0.45ms
    }
    delay_ms(100);
    printd("\r Init AGS UART2/3 Baud:%d", syspara.bdrate);

    // 参数配置
    ModbusPara.sRUN =  MB_IDEL;
    ModbusPara.sERR = ERR_NOT;
    ModbusPara.times = 0;
    ModbusPara.rCnt = 0;
    ModbusPara.HostRept = 0;
    ModbusPara.mAddrs = MB_SALVE_DEF_ADDR;
    for(cnt = 0; cnt < LENGTH_MB_DATA; cnt++)
    {
        ModbusPara.rBuf[cnt] = 0;
        ModbusPara.tBuf[cnt] = 0;
    }
}


void ModbusTimesProcess(void)
{
    if(ModbusPara.sRUN&MB_BUSY)
    {
        /* 总线检测 */
        if(ModbusPara.times < BUS_IDLE_TIME)
        {
            ModbusPara.times++;
        }
        else
        {
            //总线进入空闲,帧结束或开始
            if(ModbusPara.sRUN == MB_RECIVE_ERR)
            {
                // 接收过程中 有出现数据存储空间溢出或间隔时间超过T1.5
                ModbusPara.sERR = ERR_MB_DEVICE;
                ModbusPara.sRUN =  MB_IDEL;
            }
            else if(ModbusPara.sRUN == MB_NO_RESPONSE)
            {
                ModbusPara.sRUN = MB_IDEL;
            }
            else if(ModbusPara.sRUN == MB_RECIVE)
            {
                ModbusPara.sRUN =  MB_RECIVE_END;
            }
        }
    }
}


void ModbusSend(unsigned char length)
{
    unsigned char cnt;

    TX_EN();
    if(length)
    {
        ModbusPara.sRUN = MB_SEND;
        for(cnt=0; cnt < length; cnt++)
        {
            while((USART3->SR&0X40)==0);        //等待发送结束
            USART3->DR = ModbusPara.tBuf[cnt];
            ModbusPara.times = 0;               //重新计时。
        }
    }
    while((USART3->SR&0X40)==0);                //等待发送结束
    RX_EN();

    if(length)
    {
        ModbusPara.sRUN = MB_SEND;
        for(cnt=0; cnt < length; cnt++)
        {
            while((USART2->SR&0X40)==0);        //等待发送结束
            USART2->DR = ModbusPara.tBuf[cnt];
            ModbusPara.times = 0;               //重新计时。
        }
    }
    while((USART2->SR&0X40)==0);                //等待发送结束
    ModbusPara.sRUN = MB_IDEL;
    ModbusPara.rCnt = 0;
}

void ModbusReceive(unsigned char res)
{
    ModbusPara.times = 0;  //重新计时
    if(ModbusPara.sRUN==MB_IDEL && !ModbusPara.rCnt)
    {
        // 空闲并且数据处理结束,可以进行新的接收
        if(ModbusPara.mAddrs==res || res==MB_Broadcast_ADDR)
        {
            // 开始接收数据
            ModbusPara.sRUN = MB_RECIVE;
            ModbusPara.sERR = ERR_NOT;
            ModbusPara.rCnt = 1;
            ModbusPara.rBuf[0] = res;
        }
        else
        {
            // 非本设备地址,或非当前查询的设备,且非广播地址
            ModbusPara.sRUN = MB_NO_RESPONSE;
//            ModbusPara.sERR = ERR_MB_DEVICE_ADDR;
            ModbusPara.sERR = ERR_MB_DEVICE;
        }
    }
    else if(ModbusPara.sRUN==MB_RECIVE)
    {
        // 如果溢出或者传输过程出现时间间隔超过T1.5,都不在接收
        if(ModbusPara.rCnt < LENGTH_MB_DATA && ModbusPara.times < FRAME_ERR_TIME)
        {
            ModbusPara.rBuf[ModbusPara.rCnt] = res;
        }
        else
        {
            ModbusPara.sRUN = MB_RECIVE_ERR;
        }

        ++ModbusPara.rCnt;
    }
}

void Modbus_ERROR(void)
{
    uint16_t temp16;

    if (ERR_MB_FUN == ModbusPara.sERR || ERR_MB_ADDR == ModbusPara.sERR || 
        ERR_MB_DATA == ModbusPara.sERR)
    {
        /* 从模式,发送响应数据 */
        ModbusPara.tBuf[0] = ModbusPara.rBuf[0];			// 设备地址
        ModbusPara.tBuf[1] = ModbusPara.rBuf[1]|0X80;	    // 功能码| 0X80
        ModbusPara.tBuf[2] = ModbusPara.sERR;			    // 错误代码
        temp16 = ModbusCRC16(&ModbusPara.tBuf[0], 3);	    // 获取CRC
        ModbusPara.tBuf[3] = temp16 >> 8;
        ModbusPara.tBuf[4] = temp16 ;
        if(ModbusPara.tBuf[0] != MB_Broadcast_ADDR)
        {
            ModbusSend(5);
        }
#ifdef DEBUG_MODBUS
        printd("\r\n [%02x]error reply Func:%02x",
               ModbusPara.sERR, ModbusPara.tBuf[1]);
#endif
    }
    ModbusPara.sERR = ERR_NOT;
}

/* 功能码3 */
void MB_ReadHoldingRegisters(void)
{
    unsigned short reg_num;
    unsigned char dvc_addr, op_addr, byteCount;

    dvc_addr = ModbusPara.rBuf[0];      /* 模块地址 */
    op_addr = ModbusPara.rBuf[2];       /* 操作码/操作地址 */
    /* 地址判断 */
    if(ModbusPara.mAddrs == dvc_addr || MB_Broadcast_ADDR == dvc_addr)
    {
        ModbusPara.tBuf[0] = ModbusPara.rBuf[0];    /* 模块地址 */
        ModbusPara.tBuf[1] = ModbusPara.rBuf[1];    /* 功能码 */
        ModbusPara.tBuf[2] = ModbusPara.rBuf[2];    /* 操作码/操作地址 */
        if(0x00 == op_addr)                /* 读状态 */
        {
            ModbusPara.tBuf[3] = Valve.status;              /* 模块状态 */
            ModbusPara.tBuf[4] = Valve.spd;                 /* 速度 */
            ModbusPara.tBuf[5] = ModbusPara.mAddrs;         /* 模块地址 */
            byteCount = 6;
        }
        else if(0x02 == op_addr)           /* 读地址 */
        {
            ModbusPara.tBuf[3] = ModbusPara.mAddrs; /* 地址 */
            byteCount = 4;
        }
        else if(0x07 == op_addr)            /* 读波特率 */
        {
            I2CPageRead_Nbytes(ADDR_BAUD, LEN_BAUD, &syspara.bdrate);
            ModbusPara.tBuf[3] = syspara.bdrate;     /* 波特率 */
            byteCount = 4;
        }
        else if(0x08 == op_addr)           /* 读序列号 */
        {
            I2CPageRead_Nbytes(ADDR_SN, LEN_SN, Valve.SnCode);
            ModbusPara.tBuf[3] = Valve.SnCode[0];
            ModbusPara.tBuf[4] = Valve.SnCode[1];
            ModbusPara.tBuf[5] = Valve.SnCode[2];
            ModbusPara.tBuf[6] = Valve.SnCode[3];
            ModbusPara.tBuf[7] = Valve.SnCode[4];
            byteCount = 8;
        }
        else if(0x09 == op_addr)           /* 读速度 */
        {
            ModbusPara.tBuf[3] = Valve.spd; /* 速度 */
            byteCount = 4;
        }
        else
        {
            ModbusPara.sERR = ERR_MB_ADDR;  /* 非法数据地址 */
        }
        /* 拼接 */
        reg_num = ModbusCRC16(&ModbusPara.tBuf[0], byteCount);  /* 获取CRC */
        ModbusPara.tBuf[byteCount] = reg_num >> 8;
        byteCount++;
        ModbusPara.tBuf[byteCount] = reg_num ;
        byteCount++;
        /* 只有当地址不为广播地址且无报错时才回复 可以通过广播地址02查地址 */
        if(((MB_Broadcast_ADDR != ModbusPara.tBuf[0]) ||
                ((MB_Broadcast_ADDR == ModbusPara.tBuf[0]) && 0x02 == op_addr)) && 
                (ERR_NOT == ModbusPara.sERR))
        {
            ModbusSend(byteCount);   /* 回复 */
        }
#ifdef DEBUG_MODBUS
        printd("\r s:");
        for(uint8 i = 0; i < byteCount; i++)
            printd(" %02x", ModbusPara.tBuf[i]);
#endif
    }
    else
    {
        ModbusPara.sERR = ERR_MB_DEVICE_ADDR;   /* 非法从站设备地址 */
    }
}

/* 功能码6 */
void MB_PresetSingleHoldingRegister(void)
{
    uint16_t reg_num;
    uint8_t dvc_addr, op_addr, byteCount;

    dvc_addr = ModbusPara.rBuf[0];  /* 第1字节 站号 模块地址 */
    op_addr = ModbusPara.rBuf[2];   /* 第3字节 操作码 操作地址 */
    if((dvc_addr == ModbusPara.mAddrs) && BURN_ADDR != dvc_addr)
    {
        ModbusPara.tBuf[0] = ModbusPara.rBuf[0];    /* 设备地址 */
        ModbusPara.tBuf[1] = ModbusPara.rBuf[1];    /* 功能码 */
        ModbusPara.tBuf[2] = ModbusPara.rBuf[2];    /* 操作码/操作地址 */
        if(0x01 == op_addr)        /* 写地址 */
        {
            if((AGS_ADDR_MIN <= ModbusPara.rBuf[3] && AGS_ADDR_MAX >= ModbusPara.rBuf[3]) && 
                (6 == ModbusPara.rCnt))
            {
                ModbusPara.mAddrs = ModbusPara.rBuf[3];
                I2CPageWrite_Nbytes(ADDR_MODULE_NUM, LEN_MODULE_NUM, &ModbusPara.mAddrs);
            }
            else
            {
                ModbusPara.sERR = ERR_MB_DATA;  /* 操作数据无效 */
            }
        }
        else if(0x06 == op_addr)        /* 复位*/
        {
            if (0x00 == ModbusPara.rBuf[3] && 6 == ModbusPara.rCnt)
            {
                // 复位指令
                Valve.status = VALVE_INITING;
                Valve.initStep = 0;     /* 复位指令 */
                Valve.bNewInit = 0xff;
                Valve.passByOne = 0;
                Valve.bReInit = 1;
                Valve.ErrBlinkTime = RETRY_TIME_OUT;
                I2CPageRead_Nbytes(ADDR_PORT_CNT, LEN_PORT_CNT, &valveFix.fix.portCnt);
                I2CPageRead_Nbytes(ADDR_VALVE_FIX, LEN_VALVE_FIX, &Valve.fixOrg);
                I2CPageRead_Nbytes(ADDR_DIR_FIX, LEN_DIR_FIX, &valveFix.fix.dirGap);
            }
            else
            {
                ModbusPara.sERR = ERR_MB_DATA;  /* 操作数据无效 */
            }
        }
        else if(0x07 == op_addr)        /* 写波特率 */
        {
            if((UART_BAUD_9600 <= ModbusPara.rBuf[3] &&
                    UART_BAUD_38400 >= ModbusPara.rBuf[3]) &&
                    6 == ModbusPara.rCnt)
            {
                syspara.bdrate = ModbusPara.rBuf[3];
                I2CPageWrite_Nbytes(ADDR_BAUD, LEN_BAUD, &syspara.bdrate);
            }
            else
            {
                ModbusPara.sERR = ERR_MB_DATA;  /* 操作数据无效 */
            }
        }
        else if(0x08 == op_addr)        /* 写序列号 */
        {
            if (10 == ModbusPara.rCnt)
            {
                Valve.SnCode[0] = ModbusPara.rBuf[3];
                Valve.SnCode[1] = ModbusPara.rBuf[4];
                Valve.SnCode[2] = ModbusPara.rBuf[5];
                Valve.SnCode[3] = ModbusPara.rBuf[6];
                Valve.SnCode[4] = ModbusPara.rBuf[7];
                I2CPageWrite_Nbytes(ADDR_SN, LEN_SN, Valve.SnCode);
            }
            else
            {
                ModbusPara.sERR = ERR_MB_DATA;   /* 操作数据无效 */
            }
        }
        else if(0x09 == op_addr)        /* 写速度 */
        {
            if((SPD_MIN <= ModbusPara.rBuf[3] && SPD_MAX >= ModbusPara.rBuf[3]) && 
                6 == ModbusPara.rCnt)
            {
                Valve.spd = ModbusPara.rBuf[3];
                I2CPageWrite_Nbytes(ADDR_SPD, LEN_SPD, &Valve.spd);
            }
            else if(0 == ModbusPara.rBuf[3])
            {
                Valve.spd = INIT_SPD;
                I2CPageWrite_Nbytes(ADDR_SPD, LEN_SPD, &Valve.spd);
            }
            else
            { 
                ModbusPara.sERR = ERR_MB_DATA;  /* 操作数据无效 */
            }
            speed[AXSV] = accel[AXSV] = 100;
            decel[AXSV] = 200;
            speed[AXSV] *= (Valve.spd);
            speed[AXSV] *= (rdc.rate);
            accel[AXSV] *= (Valve.spd);
            accel[AXSV] *= (rdc.rate);
            decel[AXSV] *= (Valve.spd);
            decel[AXSV] *= (rdc.rate);
            Valve.moveFlag = 1;
        }
        else if (0x21 == op_addr) /* 写电流 */
        {
            if ((6 == ModbusPara.rCnt) && (0 <= ModbusPara.rBuf[3] && ModbusPara.rBuf[3] <= 7))
            {
                ISET(ModbusPara.rBuf[3]);
            }
            else
            {
                ISET(I_26A);
                ModbusPara.sERR = ERR_MB_DATA; /* 操作数据无效 */
            }
        }
        else if (0x22 == op_addr) /* 急停 */
        {
            if (0x00 == ModbusPara.rBuf[3] && 6 == ModbusPara.rCnt)
            {
                srd[AXSV].accel_count = -1;
                srd[AXSV].run_state = DECEL;
                Valve.status = VALVE_RUN_END;
                VALVE_ENA = DISABLE;
            }
            else
            {
                ModbusPara.sERR = ERR_MB_DATA; /* 操作数据无效 */
            }
        }
        else
        {
            ModbusPara.sERR = ERR_MB_ADDR;  /* 超出操作地址范围或者操作地址无效 */
        }
        ModbusPara.tBuf[3] = ModbusPara.rBuf[3];    /* 响应报文此位不变表示该指令应答成功 */
        byteCount = 4;
        reg_num = ModbusCRC16(&ModbusPara.tBuf[0], byteCount); /* 获取CRC */
        ModbusPara.tBuf[byteCount] = reg_num >> 8;
        byteCount++;
        ModbusPara.tBuf[byteCount] = reg_num ;
        byteCount++;
        /* 只有当地址不为广播地址且无报错时才回复 */
        if((ModbusPara.tBuf[0] != MB_Broadcast_ADDR) &&
                (ERR_NOT == ModbusPara.sERR))
        {
            ModbusSend(byteCount);   /* 回复 */
        }
#ifdef DEBUG_MODBUS
        printd("\r s:");
        for(uint8 i=0; i<byteCount; i++)
            printd(" %02x", ModbusPara.tBuf[i]);
#endif
    }
    else
    {
        ModbusPara.sERR = ERR_MB_DEVICE_ADDR;   /* 非法从站设备地址 */
    }
}

/* 功能码 0x10 */
void MB_PresetMultipleHoldingRegisters(void)
{
    unsigned short reg_num;
    unsigned char dvc_addr, op_addr, byteCount;
   

    dvc_addr = ModbusPara.rBuf[0];      /* 模块地址 */
    op_addr = ModbusPara.rBuf[2];       /* 端口编号 */
    if(dvc_addr <= AGS_ADDR_MAX)
    {
        ModbusPara.tBuf[0] = ModbusPara.rBuf[0];    /* 设备地址 */
        ModbusPara.tBuf[1] = ModbusPara.rBuf[1];    /* 功能码 */
        ModbusPara.tBuf[2] = ModbusPara.rBuf[2];    /* 操作码/操作地址 */

        /* 地址  10功能码  F0操作码  速度  方向 圈数  CRC*2 */
        if(0xF0 == op_addr)
        {
            if ((0 <= ModbusPara.rBuf[3] && SPD_MAX >= ModbusPara.rBuf[3]) &&
                (VALVE_DIR_CW == ModbusPara.rBuf[4] || VALVE_DIR_CCW == ModbusPara.rBuf[4]) &&
                (0x3F >= ModbusPara.rBuf[5]) && 9 == ModbusPara.rCnt)
            {
                uint8_t tempSpd = ModbusPara.rBuf[3];
                uint32_t tpFloat = rdc.stepRound * (ModbusPara.rBuf[5] * 0xFF + ModbusPara.rBuf[6]);

                if (tpFloat == 0)
                {
                    srd[AXSV].accel_count = -1;
                    srd[AXSV].run_state = DECEL;
                    Valve.status = VALVE_RUN_END;
                    VALVE_ENA = DISABLE;
                    printd("\r\n Pause:%d ", tpFloat);
                    return;
                }

                ///速度为0时使用设置速度，不为零使用临时速度
                if (tempSpd == 0)
                {
                    tempSpd = Valve.spd;
                } 

                Valve.dir = ModbusPara.rBuf[4];     /* 方向 */

                VALVE_ENA = ENABLE;

                speed[AXSV] = 100;
                accel[AXSV] = 100;
                decel[AXSV] = 200;
                speed[AXSV] *= (tempSpd);
                speed[AXSV] *= (rdc.rate);
                accel[AXSV] *= (tempSpd);
                accel[AXSV] *= (rdc.rate);
                decel[AXSV] *= (tempSpd);
                decel[AXSV] *= (rdc.rate);

                (Valve.dir == CCW) ? (tpFloat *= -1) : (tpFloat);
                AxisMoveRel(AXSV, (int)tpFloat, accel[AXSV] * 2, decel[AXSV] * 2, speed[AXSV]);

                printd("\r\n step:%d ", tpFloat);
            }
            else
            {
                ModbusPara.sERR = ERR_MB_DATA;  /* 操作数据无效 */
            }
            /* 响应报文此位不变表示该指令应答成功 */
            ModbusPara.tBuf[3] = ModbusPara.rBuf[3];
            byteCount = 4;
            reg_num = ModbusCRC16( &ModbusPara.tBuf[0], byteCount); /* 获取CRC */
            ModbusPara.tBuf[byteCount] = reg_num >> 8;
            byteCount++;
            ModbusPara.tBuf[byteCount] = reg_num ;
            byteCount++;
            /* 只有当地址不为广播地址且无报错时才回复 */
            if((ModbusPara.tBuf[0] != MB_Broadcast_ADDR) &&
                    (ERR_NOT == ModbusPara.sERR))
            {
                ModbusSend(byteCount);   /* 回复 */
            }
#ifdef DEBUG_MODBUS
            printd("\r s:");
            for(uint8_t i = 0; i < byteCount; i++)
                printd(" %02x", ModbusPara.tBuf[i]);
#endif
        }
        else
        {
            ModbusPara.sERR = ERR_MB_ADDR;  /* 操作地址无效 */
        }
    }
    else
    {
        /* 非法从站设备地址 */
        ModbusPara.sERR = ERR_MB_DEVICE_ADDR;
    }
}


void ModbusProces(void)
{
    if(MB_RECIVE_END == ModbusPara.sRUN)
    {
        if(LEAST_RCV_CNT < ModbusPara.rCnt)
        {
            LED_WORK = !LED_WORK;
            if(0 == ModbusCRC16(&ModbusPara.rBuf[0], ModbusPara.rCnt))
            {
#ifdef DEBUG_MODBUS
                printd("\r r:");
                for(uint8_t i = 0; i<ModbusPara.rCnt; i++)
                    printd(" %02x", ModbusPara.rBuf[i]);
#endif
                /* 第2字节 功能码 */
                /* 确认模块存在并且工作正常 */
                switch(ModbusPara.rBuf[1])
                {
                    /* 03 读功能码 */
                    case GET_HOLDING_REGT:
                        MB_ReadHoldingRegisters();
                        break;
                    /* 06 写功能码 */
                    case PRESET_HOLDING_sREGT:
                        MB_PresetSingleHoldingRegister();
                        break;
                    /* 10 复合写功能码 */
                    case PRESET_HOLDING_mREGT:
                        MB_PresetMultipleHoldingRegisters();
                        break;
                    /* 功能码错误/不支持 */
                    default:
                        ModbusPara.sERR = ERR_MB_FUN;
                        break;
                }
            }
            else
            {
                /* CRC校验失败 */
                ModbusPara.sERR = ERR_MB_DEVICE;
            }
            ModbusPara.rCnt = 0;
            Modbus_ERROR();
            ModbusPara.sRUN = MB_IDEL;
        }
        else
        {
            /* 数据长度不足 即无效数据 */
            ModbusPara.rCnt = 0;
            Modbus_ERROR();
            ModbusPara.sRUN = MB_IDEL;
        }
    }
}
