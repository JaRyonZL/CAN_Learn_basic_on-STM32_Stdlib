/*
 * @Author: JaRyon
 * @Date: 2026-06-17 15:15:02
 * @Email: 1062017995@qq.com
 */
#include "CAN.h"

/**
 * 使用CAN1外设
 * CAN_RX  => PA11 => 上拉输入
 * CAN_TX  => PA12 => 复用推挽输出
 * 
 */


/* 全局定义CAN接收消息结构体 */
CanRxMsg g_CanRxMessage;
/*全局定义CAN接收标志*/
uint8_t g_CanRxFlag;

/**
 * @brief      CAN外设模块初始化    高速CAN 125K ~ 1M  
 * @param      无
 * @retval     无
 */
void MyCAN_Init(void)
{
    /* 1. 开启时钟 => GPIOA时钟、CAN外设时钟 */
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_CAN1, ENABLE);

    /* 2. 配置GPIO引脚 */
    GPIO_InitTypeDef GPIO_InitStructure;
    /* 2.1 配置CAN_RX引脚 => PA11 => 上拉输入 */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    /* 2.2 配置CAN_TX引脚 => PA12 => 复用推挽输出 */
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOA, &GPIO_InitStructure);
    
    /* 3. 配置CAN接收FIFO0中断 */
    CAN_ITConfig(CAN1, CAN_IT_FMP0, ENABLE);

    NVIC_SetPriorityGrouping(NVIC_PriorityGroup_2);

    NVIC_InitTypeDef NVIC_InitStructure;
    NVIC_InitStructure.NVIC_IRQChannel = USB_LP_CAN1_RX0_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    /* 4. 初始化CAN外设 */
    CAN_InitTypeDef CAN_InitStructure;
    CAN_InitStructure.CAN_Mode = CAN_Mode_LoopBack;     // 环回模式
    CAN_InitStructure.CAN_Prescaler = 48;               // Baud = 36M / 48 / (1 + 2 + 3) = 125K
    CAN_InitStructure.CAN_BS1 = CAN_BS1_2tq;            // 时间段BS1 2Tq
    CAN_InitStructure.CAN_BS2 = CAN_BS2_3tq;            // 时间段BS2 3Tq
    CAN_InitStructure.CAN_SJW = CAN_SJW_2tq;            // 再同步补偿宽度 2Tq
    CAN_InitStructure.CAN_NART = DISABLE;               // 开启报文自动重传
    CAN_InitStructure.CAN_AWUM = DISABLE;               // 禁止自动唤醒     
    CAN_InitStructure.CAN_RFLM = DISABLE;               // 置0 允许接收FIFO满后新来的覆盖旧报文  
    CAN_InitStructure.CAN_TXFP = DISABLE;               // 置0 发送优先级由报文标识符决定 置1 由发送请求顺序决定
    CAN_InitStructure.CAN_TTCM = DISABLE;               // 置0 禁止时间触发通信模式
    CAN_InitStructure.CAN_ABOM = DISABLE;               // 置0 禁止自动离线管理, 软件执行后再判断隐性位
    CAN_Init(CAN1, &CAN_InitStructure);

    /* 4. 配置过滤器参数 CAN1&CAN2共用一套 */
    CAN_FilterInitTypeDef CAN_FilterInitStructure;
    CAN_FilterInitStructure.CAN_FilterNumber = 0;                           // 使用过滤器序号0 (0~13)
    /* 32位位宽的全通过滤器配置(屏蔽位全0 ID位随意) */
    CAN_FilterInitStructure.CAN_FilterIdHigh = 0x0000;                      // 过滤器ID高16位
    CAN_FilterInitStructure.CAN_FilterIdLow = 0x0000;                       // 过滤器ID低16位
    CAN_FilterInitStructure.CAN_FilterMaskIdHigh = 0x0000;                  // 过滤器屏蔽位高16位
    CAN_FilterInitStructure.CAN_FilterMaskIdLow = 0x0000;                   // 过滤器屏蔽位低16位
    CAN_FilterInitStructure.CAN_FilterScale = CAN_FilterScale_32bit;        // 设置位宽: 32位过滤器
    CAN_FilterInitStructure.CAN_FilterMode = CAN_FilterMode_IdMask;         // 过滤器工作模式: 标识符屏蔽位模式
    CAN_FilterInitStructure.CAN_FilterFIFOAssignment = CAN_Filter_FIFO0;    // 通过过滤器报文给FIFO0
    CAN_FilterInitStructure.CAN_FilterActivation = ENABLE;                  // 激活过滤器 开关
    CAN_FilterInit(&CAN_FilterInitStructure);
}



/**
 * @description: CAN发送报文
 * @param {CanTxMsg} *TxMessage - 发送报文结构体
 * @return {*}
 */
void MyCAN_Transmit(CanTxMsg *TxMessage)
{
    uint8_t TransmitMailbox = CAN_Transmit(CAN1, TxMessage);
    /* 等待发送完成 */
    uint32_t Timeout = 0;
    while(CAN_TransmitStatus(CAN1, TransmitMailbox) != CAN_TxStatus_Ok)
    {
        Timeout++;
        if (Timeout >= 100000)
        {
            /* 超时处理 */
            break;
        }
    }
}

/**
 * @description: 获取CAN接收状态 是否有待处理报文
 * @return {*} - 1: 有待处理报文 0: 无待处理报文
 */
uint8_t MyCAN_GetReceiveFlag(void)
{
    /* 检查是否有待处理的接收消息 */
    if (CAN_MessagePending(CAN1, CAN_FIFO0))
    {
        return 1;
    }
    return 0;
}

/**
 * @description: 查询式CAN接收报文
 * @param {CanRxMsg} *RxMessage - 接收报文结构体
 * @return {*}
 */
void MyCAN_Receive(CanRxMsg *RxMessage)
{
    CAN_Receive(CAN1, CAN_FIFO0, RxMessage);
}


/* CAN接收FIFO0中断服务函数 */
void USB_LP_CAN1_RX0_IRQHandler(void)
{
    if (CAN_GetITStatus(CAN1, CAN_IT_FMP0) == SET)
    {
        /* 收到一个新的报文 */
        CAN_Receive(CAN1, CAN_FIFO0, &g_CanRxMessage);
        g_CanRxFlag = 1;

        /* 注意事项: 
            1. FMP0中断发生后无需手动清除标志位，因为该中断控制使用2bit,
               当读取FIFO0时会自动清除,也就是接收邮箱报文数 
            2. 实际清除中断标志的函数也没有清除该中断的逻辑
        */
    }
}

