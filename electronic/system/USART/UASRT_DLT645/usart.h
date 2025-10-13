#ifndef __USART_H
#define __USART_H
#include "v_stdio.h"


/*****************************************************************************
** \brief        变量声明
*****************************************************************************/
// clang-format off
#define PC_USART_REC_LEN                                  200          //定义最大接收字节数 200
// clang-format on

/*****************************************************************************
** \brief        变量声明
*****************************************************************************/
extern uint8_t PC_USART_RX_BUF[PC_USART_REC_LEN]; //接收缓冲,最大USART_REC_LEN个字节.末字节为换行符
extern uint16_t PC_USART_RX_STA;                                  //接收状态标记


#define uart_recvbuf_max  255
#define uart_sendbuf_max  255
/********************************* USART收发缓存**********************************************/
typedef struct
{
	uint8_t flag;
	uint16_t len;
  uint8_t buf[uart_recvbuf_max];
} UART_RECV;	

typedef struct
{
	uint8_t start;
	uint8_t end;
  uint8_t buf[uart_recvbuf_max];
}dlms_rx_t;	

extern dlms_rx_t dlms_rx;


typedef struct
{
  uint8_t flag;
	uint16_t len;
  uint8_t buf[uart_sendbuf_max]; 
} UART_SEND;


/********************************* USART2配置**********************************************/

void uart_gpio_init(UART_TypeDef *uart_name,uint32_t mode);
void usart_init(void);
void uart_init(UART_TypeDef *uart_name, uint32_t baudrate, uint32_t FirstBit, uint32_t mode, uint32_t Parity, uint32_t WordLen, uint32_t uart_int_en);



void uart2_sendbuf(uint8_t *buff, uint8_t len);
void uart2_SendData(uint8_t ch);



void uart0_SendBuf(uint8_t *buff, uint8_t len);
void uart0_SendData(uint8_t ch);

void uart5_sendbuf(uint8_t *buff, uint8_t len);
void uart5_SendData(uint8_t ch);

//void pc_printf(const char *format, ...);
#endif 
