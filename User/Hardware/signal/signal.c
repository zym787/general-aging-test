#define _SIGNAL_GLOBALS_
#include "common.h"

// static bool optStaLst=false;
// void getOptStartStatus(void)
// {
//     optStaLst = (bool)VALVE_OPT;
// }

/*

*/
// bool GettCliffSignal(void)
// {
// }



/*
    排序
*/
void BubbleWord(uint16* array,uint8 len)
{
	uint8 i,j;
	uint16 temp;
	for(j=1;j<len;j++)
	{
		for(i=0;i<len-j;i++)
		{
			if(array[i]<array[i+1])
			{
				temp=array[i];
				array[i]=array[i+1];
				array[i+1]=temp;
			}
		}
	}
}


/*
    均值
*/
uint16 AverageN(uint16* array,uint8 len)
{
	uint8 i=0;
	uint32 sum=0;
	for(i=0;i<len;i++)
	{
        sum += *(array+i);
	}
    sum /= len;
    return sum;
}


/*

*/
uint8 SigSum(uint8 *array, uint8 len)
{
    uint8 sum=0;
    for(uint8 i=0; i<len; i++)
        sum += *(array+i);
    return sum;
}


uint16 SigSumU16(uint16 *array, uint8 len)
{
    uint16 sum=0;
    for(uint8 i=0; i<len; i++)
        sum += *(array+i);
    return sum;
}

/*
    扫描通道与信号分配
*/
void SignalScan(void)
{
}
