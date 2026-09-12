#include "bsp_usart.h"
#include "stdio.h"
#include <stdarg.h>

//void DebugUsartMain()
//{
//    u8 res;
//    res = USART_ReceiveData(USART1);
//    USART_SendData(USART1,res);
//}

//void USART1_IRQHandler(void)
//{
//    if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
//    {
//        DebugUsartMain();
//        EXTI_ClearITPendingBit(USART_IT_RXNE);
//    }
//}

//重定向c库函数printf到串口，重定向后可使用printf函数
int fputc(int ch, FILE *f)
{
    /* 发送一个字节数据到串口 */
    USART_SendData(USART1, (uint8_t) ch);

    /* 等待发送完毕 */
    while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET);

    return (ch);
}
 

void usart1_send_bytes(const uint8_t *data, uint16_t len)
{
	for (uint16_t i = 0; i < len; i++) {
        /* 等待发送数据寄存器空 */
        while (!(USART1->SR & USART_SR_TXE));
        
        /* 写入数据 */
        USART1->DR = data[i];
    }
    
    /* 等待发送完成（可选） */
    while (!(USART1->SR & USART_SR_TC));
}

void usart2_send_bytes(const uint8_t *data, uint16_t len)
{
	for (uint16_t i = 0; i < len; i++) {
        /* 等待发送数据寄存器空 */
        while (!(USART2->SR & USART_SR_TXE));
        
        /* 写入数据 */
        USART2->DR = data[i];
    }
    
    /* 等待发送完成（可选） */
    while (!(USART2->SR & USART_SR_TC));
}

void usart3_send_bytes(const uint8_t *data, uint16_t len)
{
	for (uint16_t i = 0; i < len; i++) {
        /* 等待发送数据寄存器空 */
        while (!(USART3->SR & USART_SR_TXE));
        
        /* 写入数据 */
        USART3->DR = data[i];
    }
    
    /* 等待发送完成（可选） */
    while (!(USART3->SR & USART_SR_TC));
}



void usart1_printf(const char *fmt, ...)
{
    char buf[128];
    va_list args;
    int len;

    va_start(args, fmt);
    len = vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);

    if (len <= 0) return;

    // vsnprintf 返回"本应写入的长度"，可能超过缓冲区，需要截断
    if (len > (int)sizeof(buf) - 1) {
        len = sizeof(buf) - 1;
    }

    usart1_send_bytes((const uint8_t *)buf, (uint16_t)len);
}

void bsp_usart1_init(u32 bound)
{
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1|
                           RCC_APB2Periph_GPIOA,  ENABLE);	//使能USART1，GPIOA时钟
    //GPIO端口设置
    {
        GPIO_InitTypeDef GPIO_InitStructure;
        //USART1_TX   GPIOA.9
        GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9;
        GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
        GPIO_Init(GPIOA, &GPIO_InitStructure);

        //USART1_RX	  GPIOA.10初始化
        GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
        GPIO_Init(GPIOA, &GPIO_InitStructure);
    }
    //Usart1 NVIC 配置
    {
        NVIC_InitTypeDef NVIC_InitStructure;

        NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
        NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=5 ;//抢占优先级5
        NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;		//子优先级0
        NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
        NVIC_Init(&NVIC_InitStructure);	//根据指定的参数初始化NVIC寄存器
    }
    //USART 初始化设置
    {
        USART_InitTypeDef USART_InitStructure;
        USART_InitStructure.USART_BaudRate = bound;//串口波特率
        USART_InitStructure.USART_WordLength = USART_WordLength_8b;//字长为8位数据格式
        USART_InitStructure.USART_StopBits = USART_StopBits_1;//一个停止位
        USART_InitStructure.USART_Parity = USART_Parity_No;//无奇偶校验位
        USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//无硬件数据流控制
        USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	//收发模式

        USART_Init(USART1, &USART_InitStructure); //初始化串口1
        USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);//开启串口接受中断
        USART_Cmd(USART1, ENABLE);                    //使能串口1
    }
}

void bsp_usart2_init(u32 bound)
{
    /* 使能 USART2（APB1）、GPIOA 时钟 */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA, ENABLE);
    
    // GPIO 端口设置
    {
        GPIO_InitTypeDef GPIO_InitStructure;
        
        // USART2_TX  GPIOA.2
        GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;
        GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
        GPIO_Init(GPIOA, &GPIO_InitStructure);
        
        // USART2_RX  GPIOA.3
        GPIO_InitStructure.GPIO_Pin = GPIO_Pin_3;
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
        GPIO_Init(GPIOA, &GPIO_InitStructure);
    }
    
    // USART2 NVIC 配置
    {
        NVIC_InitTypeDef NVIC_InitStructure;
        
        NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;        // 注意：USART2_IRQn
        NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 5;
        NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
        NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
        NVIC_Init(&NVIC_InitStructure);
    }
    
    // USART 初始化设置
    {
        USART_InitTypeDef USART_InitStructure;
        
        USART_InitStructure.USART_BaudRate = bound;
        USART_InitStructure.USART_WordLength = USART_WordLength_8b;
        USART_InitStructure.USART_StopBits = USART_StopBits_1;
        USART_InitStructure.USART_Parity = USART_Parity_No;
        USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
        USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
        
        USART_Init(USART2, &USART_InitStructure);              // 注意：USART2
        USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);         // 注意：USART2
        USART_Cmd(USART2, ENABLE);                             // 注意：USART2
    }
}

void bsp_usart3_init(u32 bound)
{
    /* 使能 USART2（APB1）、GPIOA 时钟 */
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);
    
    // GPIO 端口设置
    {
        GPIO_InitTypeDef GPIO_InitStructure;
        
        // USART2_TX  GPIOA.2
        GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;
        GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
        GPIO_Init(GPIOB, &GPIO_InitStructure);
        
        // USART2_RX  GPIOA.3
        GPIO_InitStructure.GPIO_Pin = GPIO_Pin_11;
        GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
        GPIO_Init(GPIOB, &GPIO_InitStructure);
    }
    
    // USART2 NVIC 配置
    {
        NVIC_InitTypeDef NVIC_InitStructure;
        
        NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;        // 注意：USART2_IRQn
        NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 5;
        NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
        NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
        NVIC_Init(&NVIC_InitStructure);
    }
    
    // USART 初始化设置
    {
        USART_InitTypeDef USART_InitStructure;
        
        USART_InitStructure.USART_BaudRate = bound;
        USART_InitStructure.USART_WordLength = USART_WordLength_8b;
        USART_InitStructure.USART_StopBits = USART_StopBits_1;
        USART_InitStructure.USART_Parity = USART_Parity_No;
        USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;
        USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
        
        USART_Init(USART3, &USART_InitStructure);              // 注意：USART2
        USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);         // 注意：USART2
        USART_Cmd(USART3, ENABLE);                             // 注意：USART2
    }
}


