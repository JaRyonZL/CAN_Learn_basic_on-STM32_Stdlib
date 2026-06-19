
#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "CAN.h"
#include "Key.h"

uint8_t KeyNum = 0;

/* 发送报文信息 */
CanTxMsg TxMessage[] = {
/*   StdID    ExtID           IDE            RTR        DLC          Data[8]       */
	{0x555, 0x00000000, CAN_Id_Standard, CAN_RTR_Data,   4, {0x11, 0x22, 0x33, 0x44}}, 
	{0x000, 0x12345678, CAN_Id_Extended, CAN_RTR_Data,   4, {0xAA, 0xBB, 0xCC, 0xDD}},
	{0x666, 0x00000000, CAN_Id_Standard, CAN_RTR_Remote, 4, {0x00, 0x00, 0x00, 0x00}},
	{0x000, 0x03456789, CAN_Id_Extended, CAN_RTR_Remote, 4, {0x00, 0x00, 0x00, 0x00}},
};


uint8_t pTxMessage = 0;


int main(void)
{
	OLED_Init();
	Key_Init();
	MyCAN_Init();
	
	OLED_ShowString(1, 1, " Rx ");
	OLED_ShowString(2, 1, "RxID:");
	OLED_ShowString(3, 1, "Leng:");
	OLED_ShowString(4, 1, "Data:");
	
	while (1)
	{
		KeyNum = Key_GetNum();
		if (KeyNum == 1)
		{
			/* 按下按键1 */

			// 发送CAN报文
			MyCAN_Transmit(&TxMessage[pTxMessage]);

			// 循环发送
			pTxMessage++;
			if (pTxMessage >= sizeof(TxMessage) / sizeof(CanTxMsg))
			{
				pTxMessage = 0;
			}
			
		}

		// 中断标志判断接收CAN报文
		if (g_CanRxFlag == 1)
		{
			/* 接收到报文 */
			g_CanRxFlag = 0;  // 中断标志位清零

			if (g_CanRxMessage.IDE == CAN_Id_Standard)
			{
				/* 接收到标准帧 */
				OLED_ShowString(1, 6, "Std");

				OLED_ShowHexNum(2, 6, g_CanRxMessage.StdId, 8);
			}
			else if(g_CanRxMessage.IDE == CAN_Id_Extended)
			{
				/* 接收到扩展帧 */
				OLED_ShowString(1, 6, "Ext");

				OLED_ShowHexNum(2, 6, g_CanRxMessage.ExtId, 8);
			}
			
			if (g_CanRxMessage.RTR == CAN_RTR_Data)
			{
				/* 接收到数据帧 */
				OLED_ShowString(1, 10, "Data  ");

				OLED_ShowHexNum(3, 6, g_CanRxMessage.DLC, 1);
				OLED_ShowHexNum(4, 6, g_CanRxMessage.Data[0], 2);
				OLED_ShowHexNum(4, 9, g_CanRxMessage.Data[1], 2);
				OLED_ShowHexNum(4, 12, g_CanRxMessage.Data[2], 2);
				OLED_ShowHexNum(4, 15, g_CanRxMessage.Data[3], 2);
			}
			else if (g_CanRxMessage.RTR == CAN_RTR_Remote)
			{
				/* 接收到遥控帧 */
				OLED_ShowString(1, 10, "Remote");

				OLED_ShowHexNum(3, 6,  g_CanRxMessage.DLC, 1);
				OLED_ShowHexNum(4, 6,  0x00, 2);
				OLED_ShowHexNum(4, 9,  0x00, 2);
				OLED_ShowHexNum(4, 12, 0x00, 2);
				OLED_ShowHexNum(4, 15, 0x00, 2);
			}
		}
	}
}
