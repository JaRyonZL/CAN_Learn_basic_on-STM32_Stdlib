/*
 * @Author: JaRyon
 * @Date: 2026-06-18 14:41:18
 * @Email: 1062017995@qq.com
 */
#include "stm32f10x.h" // Device header
#include "Delay.h"
#include "OLED.h"
#include "Timer.h"
#include "CAN.h"
#include "Key.h"

uint8_t KeyNum = 0;

/* 发送报文信息 */

// 定时发送报文信息 定义: 定时发送报文的ID为 0x100
CanTxMsg Timing_TxMessage = {
	.StdId = 0x100,
	.ExtId = 0x00000000,
	.IDE = CAN_Id_Standard,
	.RTR = CAN_RTR_Data,
	.DLC = 4,
	.Data = {0x11, 0x22, 0x33, 0x44},
};

// 定时发送标志位
uint8_t Timing_TxFlag = 0;

// 触发发送报文信息 定义: 触发发送报文的ID为 0x200
CanTxMsg Trigger_TxMessage = {
	.StdId = 0x200,
	.ExtId = 0x00000000,
	.IDE = CAN_Id_Standard,
	.RTR = CAN_RTR_Data,
	.DLC = 4,
	.Data = {0x11, 0x22, 0x33, 0x44},
};

// 触发发送标志位
uint8_t Trigger_TxFlag = 0;


// 发送请求报文信息 定义: 触发发送报文的ID为 0x300
CanTxMsg Request_TxMessage = {
	.StdId = 0x300,
	.ExtId = 0x00000000,
	.IDE = CAN_Id_Standard,
	.RTR = CAN_RTR_Data,
	.DLC = 4,
	.Data = {0x11, 0x22, 0x33, 0x44},
};


/* 接收报文信息 */
CanRxMsg RxMessage;

// 遥控帧请求标志
uint8_t Remote_Req_Flag = 0;

// 数据帧请求标志
uint8_t Data_Req_Flag = 0;

int main(void)
{
	OLED_Init();
	Key_Init();
	Timer_Init();
	MyCAN_Init();

	OLED_ShowString(1, 1, "Tx");
	OLED_ShowString(2, 1, "Tim:");
	OLED_ShowString(3, 1, "Tri:");
	OLED_ShowString(4, 1, "Req:");

	while (1)
	{
		/*定时发送报文*/
		if (Timing_TxFlag == 1)
		{
			Timing_TxFlag = 0;  // 定时发送标志位清零

			Timing_TxMessage.Data[0]++;
			Timing_TxMessage.Data[1]++;
			Timing_TxMessage.Data[2]++;
			Timing_TxMessage.Data[3]++;

			MyCAN_Transmit(&Timing_TxMessage);

			/* 发送方显示自己发送的报文 */
			OLED_ShowHexNum(2, 5, Timing_TxMessage.Data[0], 2);
			OLED_ShowHexNum(2, 8, Timing_TxMessage.Data[1], 2);
			OLED_ShowHexNum(2, 11, Timing_TxMessage.Data[2], 2);
			OLED_ShowHexNum(2, 14, Timing_TxMessage.Data[3], 2);
		}

		/* 触发发送报文 - 按键模拟 */
		KeyNum = Key_GetNum();

		if (KeyNum == 1)
		{
			/* 产生触发信号 */
			Trigger_TxFlag = 1;
		}

		/*触发发送报文*/
		if (Trigger_TxFlag == 1)
		{
			Trigger_TxFlag = 0;  // 触发发送标志位清零

			Trigger_TxMessage.Data[0]++;
			Trigger_TxMessage.Data[1]++;
			Trigger_TxMessage.Data[2]++;
			Trigger_TxMessage.Data[3]++;

			MyCAN_Transmit(&Trigger_TxMessage);

			/* 发送方显示自己发送的报文 */
			OLED_ShowHexNum(3, 5, Trigger_TxMessage.Data[0], 2);
			OLED_ShowHexNum(3, 8, Trigger_TxMessage.Data[1], 2);
			OLED_ShowHexNum(3, 11, Trigger_TxMessage.Data[2], 2);
			OLED_ShowHexNum(3, 14, Trigger_TxMessage.Data[3], 2);
		}

		/* 接收请求报文 */
		if (MyCAN_GetReceiveFlag())
		{
			/* 接受报文 */
			MyCAN_Receive(&RxMessage);

			/* 接收到请求标准遥控帧 ID-0x300 */
			if (RxMessage.IDE == CAN_Id_Standard 
				&& RxMessage.StdId == 0x300 
				&& RxMessage.RTR == CAN_RTR_Remote)
			{
				Remote_Req_Flag = 1;
			}

			/* 接收到请求标准数据帧 ID-0x3FF */
			if (RxMessage.IDE == CAN_Id_Standard 
				&& RxMessage.StdId == 0x3FF
				&& RxMessage.RTR == CAN_RTR_Data)
			{
				Data_Req_Flag = 1;
			}
			
		}

		/* 发送请求报文 */
		if (Remote_Req_Flag || Data_Req_Flag)
		{
			/* 清除请求标志 */
			if(Remote_Req_Flag == 1) Remote_Req_Flag = 0;
			if(Data_Req_Flag == 1) Data_Req_Flag = 0;

			/* 发送请求报文 */
			Request_TxMessage.Data[0]++;
			Request_TxMessage.Data[1]++;
			Request_TxMessage.Data[2]++;
			Request_TxMessage.Data[3]++;

			MyCAN_Transmit(&Request_TxMessage);

			/* 发送方显示自己发送的报文 */
			OLED_ShowHexNum(4, 5, Request_TxMessage.Data[0], 2);
			OLED_ShowHexNum(4, 8, Request_TxMessage.Data[1], 2);
			OLED_ShowHexNum(4, 11, Request_TxMessage.Data[2], 2);
			OLED_ShowHexNum(4, 14, Request_TxMessage.Data[3], 2);
		}
	}
}

void TIM2_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM2, TIM_IT_Update) == SET)
	{
		Timing_TxFlag = 1; // 定时发送标志置位

		TIM_ClearITPendingBit(TIM2, TIM_IT_Update);
	}
}
