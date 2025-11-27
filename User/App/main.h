#ifndef _MAIN_H_
#define _MAIN_H_

#ifdef _MAIN_H_GLOBALS_
#define PEXT
#else
#define PEXT extern
#endif

#include <stdio.h>

#define DESCRIPTION "Aging Test 4 Motor"
#define CONTROL "232/485 AGS"

#define SOFT_NAME "Aging Test"

/* Major-Minor-Revision */
/* Major version */
#define AT_VERSION_MAJOR 1      /**< Major version number (X.x.x) */
/* Minor version */
#define AT_VERSION_MINOR 0      /**< Minor version number (x.X.x) */
/* Revise version */
#define AT_VERSION_REVISION 5   /**< Patch version number (x.x.X) */
/* Pre-Release version: alpha,beta,rc */
#define AT_VERSION_PRERELEASE   1 /**< Patch version number (alpha,beta,rc).n */
#define AT_VERSION_PRERELEASE_FLAG "rc"

/* Double expansion needed for stringification of macro values. */
#define STR(s)          #s
#define NUM2STR(s)      STR(s)

#define AT_VERSION_STRING   NUM2STR(AT_VERSION_MAJOR)##"."##\
                            NUM2STR(AT_VERSION_MINOR)##"."##\
                            NUM2STR(AT_VERSION_REVISION)##"."##\
                            AT_VERSION_PRERELEASE_FLAG ##"."##\
                            NUM2STR(AT_VERSION_PRERELEASE)
#define AT_VERSION_CHECK(major, minor, revise, prerelease) ((major * 0x01000000) + (minor * 0x010000) + (revise * 0x0100) + (prerelease * 0x01))

#define AGING_TEST_VERSION AT_VERSION_CHECK(AT_VERSION_MAJOR, AT_VERSION_MINOR, AT_VERSION_REVISION, AT_VERSION_PRERELEASE)

#define BOARD_0 0x88
#define BOARD_1 0x66

//  v0.0.1-alpha.1      2025.11.18  初始化电机老化
//  v1.0.5-rc.1         2025.11.27  完善需求
//                                  电机老化专用_支持电流减速比速度设置_支持高级写功能_支持AGS

//------------------------------------------------------------------------------------------------------------
#define ADDR_BOARD_ID 0
#define LEN_BOARD_ID 2

#define ADDR_MODULE_NUM (ADDR_BOARD_ID + LEN_BOARD_ID)
#define LEN_MODULE_NUM 1

#define ADDR_INTVL (ADDR_MODULE_NUM + LEN_MODULE_NUM)
#define LEN_INTVL 1

#define ADDR_SPD (ADDR_INTVL + LEN_INTVL)
#define LEN_SPD 1

#define ADDR_SN (ADDR_SPD + LEN_SPD)
#define LEN_SN 5

#define ADDR_BAUD (ADDR_SN + LEN_SN)
#define LEN_BAUD 1

#define ADDR_RDC_RATE (ADDR_BAUD + LEN_BAUD)
#define LEN_RDC_RATE 1

#define ADDR_CURRENT_SET (ADDR_RDC_RATE + LEN_RDC_RATE)
#define LEN_CURRENT_SET 1

//------------------------------------------------------------------------------------------------------------

#define NORMAL_BLINK 1500  // 正常运行的闪烁间隔
#define RETRY_TIME_OUT 400 // 异常运行的闪烁间隔

#define KEY PBin(5)
#define RX_EN() (PBout(1) = 0)
#define TX_EN() (PBout(1) = 1)

    enum PROTOCAL {
        MY_MODBUS,
        EXT_COMM
    };

typedef struct
{
    uint8 typeProtocal;
    uint8 bdrate;
    bool bRdPulse;
    uint32 OptBlockLast;
    //    uint32_t totalCnt;        /* 切换次数 */
    uint32_t burnCnt; // 烧机次数
    bool bCountLastTime;
    uint32_t lastTime; // 切换时间
    uint8_t currentSet; /* 电流设置 */
    bool resetFlag; /* 复位标志 */
} _SYS_T;
PEXT _SYS_T syspara;

PEXT uint8 intCtrl;

PEXT void ParameterInit(void);
PEXT int main(void);
PEXT void DebugOut(void);
PEXT void UsrLimit(void);
PEXT void ErrBlink(void);

#undef PEXT
#endif
