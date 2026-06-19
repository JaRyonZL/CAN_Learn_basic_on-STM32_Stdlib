#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "CAN.h"
#include "Key.h"

uint8_t KeyNum = 0;

/* 发送报文信息 */
uint32_t TxID = 0x555; 
uint8_t TxLen = 4;  
uint8_t TxData[8] = {0x11, 0x22, 0x33, 0x44}; 

/* 接收报文信息 */
uint32_t RxID;
uint8_t RxLen;
uint8_t RxData[8];

int main(void)
{
	OLED_Init();
	Key_Init();
	MyCAN_Init();
	
	OLED_ShowString(1, 1, "TxID:");
	OLED_ShowHexNum(1, 6, TxID, 3);

	OLED_ShowString(2, 1, "RxID:");
	OLED_ShowString(3, 1, "Leng:");
	OLED_ShowString(4, 1, "Data:");
	
	while (1)
	{
		KeyNum = Key_GetNum();
		if (KeyNum == 1)
		{
			/* 按下按键1 */
			TxData[0]++;
			TxData[1]++;
			TxData[2]++;
			TxData[3]++;

			// 发送CAN报文
			MyCAN_Transmit(TxID, TxLen, TxData);
		}

		// 接收CAN报文
		if (MyCAN_GetReceiveFlag())
		{
			/* 接收到报文 */
			MyCAN_Receive(&RxID, &RxLen, RxData);

			OLED_ShowHexNum(2, 6, RxID, 3);
			OLED_ShowHexNum(3, 6, RxLen, 1);
			OLED_ShowHexNum(4, 6, RxData[0], 2);
			OLED_ShowHexNum(4, 9, RxData[1], 2);
			OLED_ShowHexNum(4, 12, RxData[2], 2);
			OLED_ShowHexNum(4, 15, RxData[3], 2);
		}
		
	}
}
