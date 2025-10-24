#include "usart.h"
//#include "checkmater.h"
//#include "datalayer.h"

//#include "mydlms.h"
#include "main.h"

uint8_t PC_USART_RX_BUF[PC_USART_REC_LEN]; //鎺ユ敹缂撳啿,鏈�澶SART_REC_LEN涓瓧鑺?
uint16_t PC_USART_RX_STA = 0;      
/****************串口缓存初始化***********************/


dlms_rx_t dlms_rx = {0};

static uint8_t uart0_tx_wp = 0, uart0_tx_rp = 0;
static uint8_t uart0_tx[uart_sendbuf_max] = {0};


static uint8_t uart2_tx_wp = 0, uart2_tx_rp = 0;
static uint8_t uart2_tx[uart_sendbuf_max] = {0};

static uint8_t uart5_tx_wp = 0, uart5_tx_rp = 0;
static uint8_t uart5_tx[uart_sendbuf_max] = {0};

void uart_gpio_init(UART_TypeDef *uart_name,uint32_t mode)
{	

	GPIO_InitType GPIO_InitStruct_tx;
	GPIO_InitType GPIO_InitStruct_rx;
	
	if(uart_name==UART0)
	{
		GPIO_InitStruct_tx.GPIO_Pin = GPIO_Pin_2;													
		GPIO_InitStruct_tx.GPIO_Mode = GPIO_Mode_OUTPUT_CMOS;
		GPIO_Init( (uint32_t *)GPIOB,&GPIO_InitStruct_tx);		
		
		GPIO_InitStruct_rx.GPIO_Pin = GPIO_Pin_12;
		GPIO_InitStruct_rx.GPIO_Mode = GPIO_Mode_INPUT;
		GPIO_Init((uint32_t *)GPIOA, &GPIO_InitStruct_rx);
	}
	else if(uart_name==UART1)
	{
		GPIO_InitStruct_tx.GPIO_Pin = GPIO_Pin_3;
		GPIO_InitStruct_tx.GPIO_Mode = GPIO_Mode_OUTPUT_CMOS;
		GPIO_Init( (uint32_t *)GPIOB,&GPIO_InitStruct_tx);		
		
		GPIO_InitStruct_rx.GPIO_Pin = GPIO_Pin_13;
		GPIO_InitStruct_rx.GPIO_Mode = GPIO_Mode_INPUT;
		GPIO_Init((uint32_t *)GPIOA, &GPIO_InitStruct_rx);
	}
	else if(uart_name==UART2)
	{
		GPIO_InitStruct_tx.GPIO_Pin = GPIO_Pin_4;
		GPIO_InitStruct_tx.GPIO_Mode = GPIO_Mode_OUTPUT_CMOS;
		GPIO_Init( (uint32_t *)GPIOB,&GPIO_InitStruct_tx);		
		
		GPIO_InitStruct_rx.GPIO_Pin = GPIO_Pin_14;
		GPIO_InitStruct_rx.GPIO_Mode = GPIO_Mode_INPUT;
		GPIO_Init((uint32_t *)GPIOA, &GPIO_InitStruct_rx);
	}
	else if(uart_name==UART4)
	{
		GPIO_InitStruct_tx.GPIO_Pin = GPIO_Pin_6;
		GPIO_InitStruct_tx.GPIO_Mode = GPIO_Mode_OUTPUT_CMOS;
		GPIO_Init( (uint32_t *)GPIOB,&GPIO_InitStruct_tx);		
		
		GPIO_InitStruct_rx.GPIO_Pin = GPIO_Pin_0;
		GPIO_InitStruct_rx.GPIO_Mode = GPIO_Mode_INPUT;
		GPIO_Init((uint32_t *)GPIOB, &GPIO_InitStruct_rx);
	}
	else if(uart_name==UART5)
	{
		GPIO_InitStruct_tx.GPIO_Pin = GPIO_Pin_7;
		GPIO_InitStruct_tx.GPIO_Mode = GPIO_Mode_OUTPUT_CMOS;
		GPIO_Init( (uint32_t *)GPIOB,&GPIO_InitStruct_tx);		
		
		GPIO_InitStruct_rx.GPIO_Pin = GPIO_Pin_1;
		GPIO_InitStruct_rx.GPIO_Mode = GPIO_Mode_INPUT;
		GPIO_Init((uint32_t *)GPIOB, &GPIO_InitStruct_rx);
	}
}

void uart_interrupt_IRQn_init(UART_TypeDef *uart_name,IRQn_Type	temp)
{
	if(uart_name==UART0)
	{
			temp = UART0_IRQn;
	}
	else if(uart_name==UART1)
	{
			temp = UART1_IRQn;
	}
	else if(uart_name==UART2)
	{
			temp = UART2_IRQn;
	}
	else if(uart_name==UART4)
	{
			temp = UART4_IRQn;
	}
	else if(uart_name==UART5)
	{
			temp = UART5_IRQn;
	}
}

/**
 * @brief
 *
 * 通用串口初始化，可以配置大多数参数
 *
 * @param uart_name	串口名：/UART0/UART1/UART2/UART4/UART5
 * @param baudrate	波特率：/1200 9600 等
 * @param FirstBit 	高位先传/低位先传：UART_FIRSTBIT_LSB/UART_FIRSTBIT_MSB
 * @param mode		收发使能：/UART_MODE_OFF/UART_MODE_RX/UART_MODE_TX/UART_MODE_Msk
 * @param Parity	校验：/UART_PARITY_NONE/UART_PARITY_0(固定为0)/UART_PARITY_1(固定为1)/UART_PARITY_EVEN/UART_PARITY_ODD
 * @param WordLen	数据长度：/UART_WORDLEN_8B/UART_WORDLEN_9B
 * @param uart_int_en 中断使能：/UART_INT_NONE/UART_INT_RX/UART_INT_TXDONE/UART_INT_TXRX
 * @return 无
 */

void uart_init(UART_TypeDef *uart_name, uint32_t baudrate, uint32_t FirstBit, uint32_t mode, uint32_t Parity, uint32_t WordLen, uint32_t uart_int_en)
{
	UART_InitType UART_InitStruct;
	IRQn_Type	interrupt_IRQn;
	
//	uart_interrupt_IRQn_init(uart_name,interrupt_IRQn);

	if(uart_name==UART0)
	{
			interrupt_IRQn = UART0_IRQn;
	}
	else if(uart_name==UART1)
	{
			interrupt_IRQn = UART1_IRQn;
	}
	else if(uart_name==UART2)
	{
			interrupt_IRQn = UART2_IRQn;
	}
	else if(uart_name==UART4)
	{
			interrupt_IRQn = UART4_IRQn;
	}
	else if(uart_name==UART5)
	{
			interrupt_IRQn = UART5_IRQn;
	}	
	
//	uart_gpio_init(uart_name,mode);
	UART_DeInit(uart_name);
	UART_InitStruct.Baudrate = baudrate;
	UART_InitStruct.FirstBit = FirstBit;
	UART_InitStruct.Mode = mode;
	UART_InitStruct.Parity = Parity;
	UART_InitStruct.WordLen = WordLen;
	UART_Init(uart_name, &UART_InitStruct);
	
	
	switch (uart_int_en)
	{
	case UART_INT_NONE:
		UART_ClearINTStatus(uart_name, UART_INTSTS_Msk);
		CORTEX_SetPriority_ClearPending_EnableIRQ(interrupt_IRQn, 3);
		break;
	case UART_INT_RX:
		UART_INTConfig(uart_name, UART_INT_RX, ENABLE); // 开启接收中断
		UART_ClearINTStatus(uart_name, UART_INTSTS_Msk);
		CORTEX_SetPriority_ClearPending_EnableIRQ(interrupt_IRQn, 3);
		break;
	case UART_INT_TXDONE:
		UART_INTConfig(uart_name, UART_INT_TXDONE, ENABLE); // 开启接收中断
		UART_ClearINTStatus(uart_name, UART_INTSTS_Msk);
		CORTEX_SetPriority_ClearPending_EnableIRQ(interrupt_IRQn, 3);
		break;
	case UART_INT_TXRX:
		UART_INTConfig(uart_name, UART_INT_RX, ENABLE);		// 开启接收中断
		UART_INTConfig(uart_name, UART_INT_TXDONE, ENABLE); // 开启接收中断
		UART_ClearINTStatus(uart_name, UART_INTSTS_Msk);
		CORTEX_SetPriority_ClearPending_EnableIRQ(interrupt_IRQn, 3);
		break;
	default:
		UART_ClearINTStatus(uart_name, UART_INTSTS_Msk);
		break;
	}
}



/*****************************************************************************************************
鍑芥暟鍚嶇О锛?void pc_usart_rx_irq(void)
鍑芥暟鍔熻兘锛?瀵筓SART鎺ユ敹涓柇鏈嶅姟绋嬪簭
杈撳叆鍙傛暟锛?鏃?
杩斿洖鍙傛暟锛?鏃?
******************************************************************************************************/
void pc_usart_rx_byte(uint8_t res)
{
        if ((PC_USART_RX_STA & 0x8000) == 0) //鎺ユ敹鏈畬鎴?
        {
                if (PC_USART_RX_STA & 0x4000) //鎺ユ敹鍒颁簡'\r'
                {
                        if (res != '\n')
                                PC_USART_RX_STA = 0; //鎺ユ敹閿欒,閲嶆柊寮�濮?
                        else
                                PC_USART_RX_STA |= 0x8000; //鎺ユ敹瀹屾垚浜?
                }
                else //杩樻病鏀跺埌'\r'
                {
                        if (res == '\r')
                                PC_USART_RX_STA |= 0x4000;
                        else
                        {
                                PC_USART_RX_BUF[PC_USART_RX_STA & 0X3FFF] = res;
                                PC_USART_RX_STA++;
                                if (PC_USART_RX_STA > (PC_USART_REC_LEN - 1))
                                        PC_USART_RX_STA = 0; //鎺ユ敹鏁版嵁閿欒,閲嶆柊寮�濮嬫帴鏀?
                        }
                }
        }
}


void uart0_SendBuf(uint8_t *buff, uint8_t len)
{		
		if(len)
		{
			if (uart0_tx_wp == uart0_tx_rp)
			{
					for (uint8_t i = 1; i < len; i++)
					{
							uart0_tx[uart0_tx_wp] = buff[i];
							uart0_tx_wp = (uart0_tx_wp + 1) % uart_sendbuf_max;
					}
					UART_SendData(UART0, buff[0]);
			}
			else
			{
					for (uint8_t i = 0; i < len; i++)
					{
							uart0_tx[uart0_tx_wp] = buff[i];
							uart0_tx_wp = (uart0_tx_wp + 1) % uart_sendbuf_max;
					}
			}
		}
}

void uart0_SendData(uint8_t ch)
{
	  if (uart0_tx_wp == uart0_tx_rp)
    {
        UART_SendData(UART0,ch); // Write first char directly to the UART SFR
    }
    else
    {
        uart0_tx[uart0_tx_wp] = ch;
        uart0_tx_wp = (uart0_tx_wp + 1) % uart_sendbuf_max;
    }
}

void UART0_IRQHandler() // UART0_IRQHandler中断服务函数
{
	static uint8_t data;
	if (UART_GetINTStatus(UART0, UART_INTSTS_RX))
	{
		UART_ClearINTStatus(UART0, UART_INTSTS_RX);
		
		data = UART_ReceiveData(UART0);	

		if(!DLT645Data.recv.end)
		{
				DLT645Data.recv.start = 1;
				
				uw_Delay_Dlt645_1ms = DLT645_RECV_DELAY_TIME;
				
				DLT645Data.recv.buf[DLT645Data.recv.len++] = data;
			
		}
		//		pc_usart_rx_byte(data);
		}
	else// if (UART_GetINTStatus(UART2, UART_INTSTS_TXDONE))
	{		
		UART_ClearFlag(UART0, UART_FLAG_TXDONE);
		if (uart0_tx_wp != uart0_tx_rp)     
		{	
			UART_SendData(UART0, uart0_tx[uart0_tx_rp]);
			uart0_tx_rp = (uart0_tx_rp + 1) % uart_sendbuf_max;
		}
	}
}


void uart2_sendbuf(uint8_t *buff, uint8_t len)
{		
		if(len)
		{
			if (uart2_tx_wp == uart2_tx_rp)	//if (uart2_tx_cnt == 0)
			{
					for (uint8_t i = 1; i < len; i++)
					{
							uart2_tx[uart2_tx_wp] = buff[i];
							uart2_tx_wp = (uart2_tx_wp + 1) % uart_sendbuf_max;
//							uart2_tx_cnt++;
					}
					UART_SendData(UART2, buff[0]);
//					uart2_tx_cnt++;
			}
			else
			{
					for (uint8_t i = 0; i < len; i++)
					{
							uart2_tx[uart2_tx_wp] = buff[i];
							uart2_tx_wp = (uart2_tx_wp + 1) % uart_sendbuf_max;
//							uart2_tx_cnt++;
					}
			}
		}
}

void uart2_SendData(uint8_t ch)
{
	  if (uart2_tx_wp == uart2_tx_rp)// if (uart2_tx_cnt == 0)
    {
        UART_SendData(UART2,ch); // Write first char directly to the UART SFR
//        uart2_tx_cnt++;
    }
    else
    {
        uart2_tx[uart2_tx_wp] = ch;
        uart2_tx_wp = (uart2_tx_wp + 1) % uart_sendbuf_max;
//        uart2_tx_cnt++;
    }
}

void UART2_IRQHandler() // UART2_IRQHandler中断服务函数
{
	static uint8_t data;
	if (UART_GetINTStatus(UART2, UART_INTSTS_RX))
	{
		UART_ClearINTStatus(UART2, UART_INTSTS_RX);
		
		data = UART_ReceiveData(UART2);
		
		dlms_rx.buf[dlms_rx.end] = data;
		dlms_rx.end++;
		if(dlms_rx.end>uart_recvbuf_max-1)
		{
			dlms_rx.end = 0;
		}
	}
	else// if (UART_GetINTStatus(UART2, UART_INTSTS_TXDONE))
	{		
		UART_ClearFlag(UART2, UART_FLAG_TXDONE);

		if (uart2_tx_wp != uart2_tx_rp)     
		{	
			UART_SendData(UART2, uart2_tx[uart2_tx_rp]);
			uart2_tx_rp = (uart2_tx_rp + 1) % uart_sendbuf_max;
		}
	}
}

void uart5_sendbuf(uint8_t *buff, uint8_t len)
{		
		if(len)
		{
			if (uart5_tx_wp == uart5_tx_rp)
			{
					for (uint8_t i = 1; i < len; i++)
					{
							uart5_tx[uart5_tx_wp] = buff[i];
							uart5_tx_wp = (uart5_tx_wp + 1) % uart_sendbuf_max;
					}
					UART_SendData(UART5, buff[0]);
			}
			else
			{
					for (uint8_t i = 0; i < len; i++)
					{
							uart5_tx[uart5_tx_wp] = buff[i];
							uart5_tx_wp = (uart5_tx_wp + 1) % uart_sendbuf_max;
					}
			}
		}
}

void uart5_SendData(uint8_t ch)
{
	  if (uart5_tx_wp == uart5_tx_rp)
    {
        UART_SendData(UART5,ch); // Write first char directly to the UART SFR
    }
    else
    {
        uart5_tx[uart5_tx_wp] = ch;
        uart5_tx_wp = (uart5_tx_wp + 1) % uart_sendbuf_max;
    }
}

void UART5_IRQHandler() // UART0_IRQHandler中断服务函数
{
	static uint8_t data;
	if (UART_GetINTStatus(UART5, UART_INTSTS_RX))
	{
		UART_ClearINTStatus(UART5, UART_INTSTS_RX);
		
		data = UART_ReceiveData(UART5);	
	 
		}
	else// if (UART_GetINTStatus(UART2, UART_INTSTS_TXDONE))
	{		
		UART_ClearFlag(UART5, UART_FLAG_TXDONE);
		if (uart5_tx_wp != uart5_tx_rp)     
		{	
			UART_SendData(UART5, uart5_tx[uart5_tx_rp]);
			uart5_tx_rp = (uart5_tx_rp + 1) % uart_sendbuf_max;
		}
	}
}

void usart_init(void)
{
	uart_init(UART0,9600,UART_FIRSTBIT_LSB,UART_MODE_Msk,UART_PARITY_NONE,UART_WORDLEN_8B,UART_INT_TXRX);
	uart_init(UART2,9600,UART_FIRSTBIT_LSB,UART_MODE_Msk,UART_PARITY_NONE,UART_WORDLEN_8B,UART_INT_TXRX);	
	uart_init(UART5,9600,UART_FIRSTBIT_LSB,UART_MODE_Msk,UART_PARITY_NONE,UART_WORDLEN_8B,UART_INT_TXRX);
	
	uart0_tx_wp = 0;
	uart0_tx_rp = 0;
	uart2_tx_wp = 0;
	uart2_tx_rp = 0;
	uart5_tx_wp = 0;
	uart5_tx_rp = 0;
}


