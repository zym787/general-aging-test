#define _VALVE_GLOBALS_
#include "common.h"

void getPrePort(void)
{
}


/*
 * 阀门初始化
 */
void InitValve(void)
{
}

/*
    原点与端口光耦的信号激时，分别激活急停功能，确保停止的位置够精确
*/
//#define PULSE_CNT_EN
void ValveLimitDetect(void)
{
    ++Valve.stpCnt;

    // if(Valve.status&VALVE_INITING || Valve.portDes==valveFix.fix.portCnt)
    if (Valve.status & VALVE_INITING)
    {// 初始化完成，找到10号位原点

        Valve.status &= ~VALVE_RUNNING;
        Valve.status |= VALVE_RUN_END;
        // 清时间，保证不会连续复位转动
        timerPara.timeMilli = 0;
    }
}


/*
    设置地址为64号的时候，模块会自动启动烧机测试模式
*/
void TestBurn(void)
{
}
