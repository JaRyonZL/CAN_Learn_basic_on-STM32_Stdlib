/*
 * @Author: JaRyon
 * @Date: 2026-06-18 14:41:18
 * @Email: 1062017995@qq.com
 */
#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "CAN.h"
#include "Key.h"

uint8_t KeyNum = 0;

/* 发送报文信息 */
CanTxMsg TxMessage[] = {
/*   StdId     ExtId         IDE             RTR        DLC         Data[8]          */
	{0x100, 0x00000000, CAN_Id_Standard, CAN_RTR_Data,   4, {0x11, 0x22, 0x33, 0x44}},
	{0x101, 0x00000000, CAN_Id_Standard, CAN_RTR_Data,   4, {0x11, 0x22, 0x33, 0x44}},
	{0x1FE, 0x00000000, CAN_Id_Standard, CAN_RTR_Data,   4, {0x11, 0x22, 0x33, 0x44}},
	{0x1FF, 0x00000000, CAN_Id_Standard, CAN_RTR_Data,   4, {0x11, 0x22, 0x33, 0x44}},
	
	{0x200, 0x00000000, CAN_Id_Standard, CAN_RTR_Remote, 4, {0x00, 0x00, 0x00, 0x00}},
	{0x201, 0x00000000, CAN_Id_Standard, CAN_RTR_Remote, 4, {0x00, 0x00, 0x00, 0x00}},
	{0x2FE, 0x00000000, CAN_Id_Standard, CAN_RTR_Remote, 4, {0x00, 0x00, 0x00, 0x00}},
	{0x2FF, 0x00000000, CAN_Id_Standard, CAN_RTR_Remote, 4, {0x00, 0x00, 0x00, 0x00}},
	
	{0x310, 0x00000000, CAN_Id_Standard, CAN_RTR_Data,   4, {0x11, 0x22, 0x33, 0x44}},
	{0x311, 0x00000000, CAN_Id_Standard, CAN_RTR_Data,   4, {0x11, 0x22, 0x33, 0x44}},
	{0x31E, 0x00000000, CAN_Id_Standard, CAN_RTR_Data,   4, {0x11, 0x22, 0x33, 0x44}},
	{0x31F, 0x00000000, CAN_Id_Standard, CAN_RTR_Data,   4, {0x11, 0x22, 0x33, 0x44}},
	
	{0x320, 0x00000000, CAN_Id_Standard, CAN_RTR_Data,   4, {0x11, 0x22, 0x33, 0x44}},
	{0x321, 0x00000000, CAN_Id_Standard, CAN_RTR_Data,   4, {0x11, 0x22, 0x33, 0x44}},
	{0x32E, 0x00000000, CAN_Id_Standard, CAN_RTR_Data,   4, {0x11, 0x22, 0x33, 0x44}},
	{0x32F, 0x00000000, CAN_Id_Standard, CAN_RTR_Data,   4, {0x11, 0x22, 0x33, 0x44}},
};

/* 接收报文信息 */
CanRxMsg RxMessage;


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

		// 接收CAN报文
		if (MyCAN_GetReceiveFlag())
		{
			/* 接收到报文 */
			MyCAN_Receive(&RxMessage);

			if (RxMessage.IDE == CAN_Id_Standard)
			{
				/* 接收到标准帧 */
				OLED_ShowString(1, 6, "Std");

				OLED_ShowHexNum(2, 6, RxMessage.StdId, 8);
			}
			else if(RxMessage.IDE == CAN_Id_Extended)
			{
				/* 接收到扩展帧 */
				OLED_ShowString(1, 6, "Ext");

				OLED_ShowHexNum(2, 6, RxMessage.ExtId, 8);
			}
			
			if (RxMessage.RTR == CAN_RTR_Data)
			{
				/* 接收到数据帧 */
				OLED_ShowString(1, 10, "Data  ");

				OLED_ShowHexNum(3, 6, RxMessage.DLC, 1);
				OLED_ShowHexNum(4, 6, RxMessage.Data[0], 2);
				OLED_ShowHexNum(4, 9, RxMessage.Data[1], 2);
				OLED_ShowHexNum(4, 12, RxMessage.Data[2], 2);
				OLED_ShowHexNum(4, 15, RxMessage.Data[3], 2);
			}
			else if (RxMessage.RTR == CAN_RTR_Remote)
			{
				/* 接收到遥控帧 */
				OLED_ShowString(1, 10, "Remote");

				OLED_ShowHexNum(3, 6,  RxMessage.DLC, 1);
				OLED_ShowHexNum(4, 6,  0x00, 2);
				OLED_ShowHexNum(4, 9,  0x00, 2);
				OLED_ShowHexNum(4, 12, 0x00, 2);
				OLED_ShowHexNum(4, 15, 0x00, 2);
			}
		}
	}
}
