/*
 * @Author: JaRyon
 * @Date: 2026-06-18 20:45:15
 * @Email: jaryonzl@163.com
 */
#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "OLED.h"
#include "CAN.h"
#include "Key.h"

uint8_t KeyNum = 0;

/* 发送报文信息 */
/* 请求报文 - 遥控帧 */
CanTxMsg Request_RemoteMsg = {
	.StdId = 0x300,
	.ExtId = 0x00000000,
	.IDE = CAN_Id_Standard,
	.RTR = CAN_RTR_Remote,
	.DLC = 0,
	.Data = {0x00},
};

/* 请求报文 - 数据帧 */
CanTxMsg Request_DataMsg = {
	.StdId = 0x3FF,
	.ExtId = 0x00000000,
	.IDE = CAN_Id_Standard,
	.RTR = CAN_RTR_Data,
	.DLC = 4,
	.Data = {0x01, 0x02, 0x03, 0x04},
};

/* 接收报文信息 */
CanRxMsg RxMessage;

int main(void)
{
	OLED_Init();
	Key_Init();
	MyCAN_Init();

	OLED_ShowString(1, 1, "Rx");
	OLED_ShowString(2, 1, "Tim:");
	OLED_ShowString(3, 1, "Tri:");
	OLED_ShowString(4, 1, "Req:");

	while (1)
	{
		KeyNum = Key_GetNum();
		/*按键1按下 - 发送遥控帧请求报文 */
		if (KeyNum == 1)
		{
			MyCAN_Transmit(&Request_RemoteMsg);
		}
		if (KeyNum == 2)
		{
			MyCAN_Transmit(&Request_DataMsg);
		}


		if (MyCAN_GetReceiveFlag())
		{
			/*接收报文*/
			MyCAN_Receive(&RxMessage);

			if (RxMessage.RTR == CAN_RTR_DATA) // 收到数据帧
			{
				/* 接收定时数据帧 */
				if (RxMessage.StdId == 0x100 && RxMessage.IDE == CAN_Id_Standard)
				{
					OLED_ShowHexNum(2, 5, RxMessage.Data[0], 2);
					OLED_ShowHexNum(2, 8, RxMessage.Data[1], 2);
					OLED_ShowHexNum(2, 11, RxMessage.Data[2], 2);
					OLED_ShowHexNum(2, 14, RxMessage.Data[3], 2);
				}

				/* 接收触发数据帧 */
				if (RxMessage.StdId == 0x200 && RxMessage.IDE == CAN_Id_Standard)
				{
					OLED_ShowHexNum(3, 5, RxMessage.Data[0], 2);
					OLED_ShowHexNum(3, 8, RxMessage.Data[1], 2);
					OLED_ShowHexNum(3, 11, RxMessage.Data[2], 2);
					OLED_ShowHexNum(3, 14, RxMessage.Data[3], 2);
				}

				/* 接收请求数据帧 */
				if (RxMessage.StdId == 0x300 && RxMessage.IDE == CAN_Id_Standard)
				{
					OLED_ShowHexNum(4, 5, RxMessage.Data[0], 2);
					OLED_ShowHexNum(4, 8, RxMessage.Data[1], 2);
					OLED_ShowHexNum(4, 11, RxMessage.Data[2], 2);
					OLED_ShowHexNum(4, 14, RxMessage.Data[3], 2);
				}
			}
		}
	}
}
