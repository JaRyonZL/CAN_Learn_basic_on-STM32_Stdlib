#ifndef __CAN_H
#define __CAN_H


#include "stm32f10x.h"


/**
 * @brief      CAN外设模块初始化    高速CAN 125K ~ 1M  
 * @param      无
 * @retval     无
 */
void MyCAN_Init(void);


/**
 * @description: CAN发送报文
 * @param {CanTxMsg} *TxMessage - 发送报文结构体
 * @return {*}
 */
void MyCAN_Transmit(CanTxMsg *TxMessage);


/**
 * @description: 获取CAN接收状态 是否有待处理报文
 * @return {*} - 1: 有待处理报文 0: 无待处理报文
 */
uint8_t MyCAN_GetReceiveFlag(void);


/**
 * @description: CAN接收报文
 * @param {CanRxMsg} *RxMessage - 接收报文结构体
 * @return {*}
 */
void MyCAN_Receive(CanRxMsg *RxMessage);



#endif // __CAN_H
