#ifndef __USART_H
#define __USART_H
#include "v_stdio.h"

extern uint8_t uart_buf1[1];
extern uint8_t flag;

/*****************************************************************************
** \brief        变量声明
*****************************************************************************/
// clang-format off
#define PC_USART_REC_LEN                                  200          //定义最大接收字节数 200
#define ELC_USART_REC_LEN                                  200          //定义最大接收字节数 200
// clang-format on

#define uart_recvbuf_max  530
#define uart_sendbuf_max  530


#define UART_INFRARED_TX_GPIO_PIN	GPIO_Pin_4
#define UART_INFRARED_TX_GPIO_TYPE	GPIOB
#define UART_INFRARED_RX_GPIO_PIN	GPIO_Pin_14
#define UART_INFRARED_RX_GPIO_TYPE	GPIOA

#define UART_485_TX_GPIO_PIN	GPIO_Pin_6
#define UART_485_TX_GPIO_TYPE	GPIOB
#define UART_485_RX_GPIO_PIN	GPIO_Pin_0
#define UART_485_RX_GPIO_TYPE	GPIOB

#define UART_jl_TX_GPIO_PIN	GPIO_Pin_7
#define UART_jl_TX_GPIO_TYPE	GPIOB
#define UART_jl_RX_GPIO_PIN	GPIO_Pin_1
#define UART_jl_RX_GPIO_TYPE	GPIOB






#define UART_INFRARED_IRQHANDLER UART2_IRQHandler
#define UART_INFRARED_UART	UART2



extern uint16_t uart_infrared_tx_wp , uart_infrared_tx_rp ;
extern uint16_t uart_485_tx_wp , uart_485_tx_rp ;
extern uint16_t uart_mz_tx_wp , uart_mz_tx_rp ;
extern uint16_t uart_jl_tx_wp , uart_jl_tx_rp ;

extern uint8_t uart_choose;

extern uint8_t PC_USART_RX_BUF[PC_USART_REC_LEN];
extern uint16_t PC_USART_RX_STA ;

/********************************* USART收发缓存**********************************************/

typedef enum{
	uart_infred = 0, 
	uart_485,
	uart_hplc,
	uart_ic
} dlms_recv_uart_op;

typedef struct
{
	uint8_t flag;
	uint16_t len;
  uint8_t buf[uart_recvbuf_max];
} UART_RECV;	

typedef struct
{
	uint16_t start;
	uint16_t end;
  uint8_t buf[uart_recvbuf_max];
}dlms_rx_t;	

extern dlms_rx_t dlms_rx;
extern uint16_t DLMS_RECV_STA;


typedef struct
{
	uint16_t start;
	uint16_t end;
  uint8_t buf[uart_recvbuf_max];
}dlms_write_setting_t;	


typedef struct
{
  uint16_t flag;
	uint16_t len;
  uint8_t buf[uart_sendbuf_max]; 
} UART_SEND;


/********************************* USART配置**********************************************/

void uart_gpio_init(UART_Type *uart_name);
void usart_init(void);
void uart_init(UART_Type *uart_name, uint32_t baudrate, uint32_t FirstBit, uint32_t mode, uint32_t Parity, uint32_t uart_int_en);

void uart_mz_sendBuf(uint8_t *buff, uint16_t len);
void uart_mz_sendData(uint8_t ch);

void uart_infrared_sendBuf(uint8_t *buff, uint16_t len);
void uart_infrared_sendData(uint8_t ch);

void uart_485_sendbuf(uint8_t *buff, uint16_t len);
void uart_485_sendData(uint8_t ch);

void uart_jl_sendbuf(uint8_t *buff, uint16_t len);
void uart_jl_SendData(uint8_t ch);

void Reinit_usart_Event_Proc(void);

void DLMS_RECV(uint8_t data);
static void dlms_hdlc_recv_byte(uint8_t data);
void dlms_uart_send_data(uint8_t * send_data, uint16_t send_len);


#endif 
