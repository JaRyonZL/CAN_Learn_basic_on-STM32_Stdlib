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
 * @description: 通过CAN发送数据
 * @param {uint32_t} ID - 发送的报文ID
 * @param {uint8_t} len - 发送数据的长度
 * @param {uint8_t*} data - 发送的数据
 * @return {*}
 */
void MyCAN_Transmit(uint32_t ID, uint8_t len, uint8_t* data);


/**
 * @description: 获取CAN接收状态 是否有待处理报文
 * @return {*} - 1: 有待处理报文 0: 无待处理报文
 */
uint8_t MyCAN_GetReceiveFlag(void);


/**
 * @description: 接收CAN报文
 * @param {uint32_t *} ID   - 接收的报文ID
 * @param {uint8_t *} len   - 接收数据的长度
 * @param {uint8_t*} data   - 接收的数据内容
 * @note  - 需要先调用MyCAN_GetReceiveFlag()检查是否有待处理报文
 *        - 这里假设接收的是标准帧
 * @return {*}
 */
void MyCAN_Receive(uint32_t * ID, uint8_t * len, uint8_t* data);

#endif // __CAN_H
