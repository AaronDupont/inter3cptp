#ifndef __USART_H
#define __USART_H
#include "v_stdio.h"

extern uint8_t uart_buf1[1];
extern uint8_t flag;

/*****************************************************************************
** \brief        变量声明
*****************************************************************************/

// 通讯方式
#define communication_type_Normal			1	// 通用型（4G、lora、NB）接入能源系统
#define communication_type_4GTrans				0	// 4G 透传使用DLMS协议			


// clang-format off
#define PC_USART_REC_LEN                                  200          //定义最大接收字节数 200
#define ELC_USART_REC_LEN                                  200          //定义最大接收字节数 200
// clang-format on

#define uart_recvbuf_max  255
#define uart_sendbuf_max  255


#define uart_secrect_buf_max  255

extern uint8_t uart0_tx_wp , uart0_tx_rp ;
extern uint8_t uart1_tx_wp , uart1_tx_rp ;
extern uint8_t uart1_rec_flag;
 
 /* 基表AT缓存 */
extern uint8_t PC_USART_RX_BUF[PC_USART_REC_LEN];
extern uint16_t PC_USART_RX_STA;

/* 无线模组AT缓存 */
extern uint8_t ELC_USART_RX_BUF[ELC_USART_REC_LEN];
extern uint16_t ELC_USART_RX_STA;

 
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
	uint8_t start;
	uint8_t end;
  uint8_t buf[uart_recvbuf_max];
}dlms_write_setting_t;	


typedef struct
{
  uint8_t flag;
	uint16_t len;
  uint8_t buf[uart_sendbuf_max]; 
} UART_SEND;


/********************************* USART2配置**********************************************/

void uart_gpio_init(UART_TypeDef *uart_name);
void usart_init(void);
void uart_init(UART_TypeDef *uart_name, uint32_t baudrate, uint32_t FirstBit, uint32_t mode, uint32_t Parity, uint32_t WordLen, uint32_t uart_int_en);



void uart1_sendbuf(uint8_t *buff, uint8_t len);
void uart1_SendData(uint8_t ch);


void uart0_SendBuf(uint8_t *buff, uint8_t len);
void uart0_SendData(uint8_t ch);


void uart2_sendbuf(uint8_t *buff, uint8_t len);
void uart2_SendData(uint8_t ch);


void uart5_sendbuf(uint8_t *buff, uint8_t len);
void uart5_SendData(uint8_t ch);


extern uint8_t uART0_F;
extern uint8_t dataqqq1;
//void pc_printf(const char *format, ...);
#endif 
