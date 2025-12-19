/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■usart.c
****摘    要：■串口模块
******************************************************************************************************/
#include "usart.h"
#include "checkmater.h"
#include "datalayer.h"

//#include "mydlms.h"
#include "main.h"

/* 基表AT缓存 */
uint8_t PC_USART_RX_BUF[PC_USART_REC_LEN];
uint16_t PC_USART_RX_STA = 0;

/* 无线模组AT缓存 */
uint8_t ELC_USART_RX_BUF[ELC_USART_REC_LEN];
uint16_t ELC_USART_RX_STA = 0;


/* 无线模组接收标志位 */
uint8_t uart1_rec_flag = 0;	





/****************串口缓存初始化***********************/

dlms_rx_t dlms_rx = {0};
dlms_write_setting_t dlms_write_setting = {0};

/* 485串口 */
uint8_t uart0_tx_wp = 0, uart0_tx_rp = 0;
static uint8_t uart0_tx[uart_sendbuf_max] = {0};

/* 无线模组串口 */
uint8_t uart1_tx_wp = 0, uart1_tx_rp = 0;
static uint8_t uart1_tx[uart_sendbuf_max] = {0};

/* 红外串口 */
uint8_t uart2_tx_wp = 0, uart2_tx_rp = 0;
static uint8_t uart2_tx[uart_sendbuf_max] = {0};

/* 计量芯片串口 */
static uint8_t uart5_tx_wp = 0, uart5_tx_rp = 0;
static uint8_t uart5_tx[uart_sendbuf_max] = {0};

void uart_gpio_init(UART_TypeDef *uart_name)
{

    GPIO_InitType GPIO_InitStruct_tx;
    GPIO_InitType GPIO_InitStruct_rx;

	/* 485串口*/
    if(uart_name == UART0)
    {
        GPIO_InitStruct_tx.GPIO_Pin = GPIO_Pin_2;
        GPIO_InitStruct_tx.GPIO_Mode = GPIO_Mode_OUTPUT_CMOS;
        GPIO_Init( (uint32_t *)GPIOB, &GPIO_InitStruct_tx);

        GPIO_InitStruct_rx.GPIO_Pin = GPIO_Pin_12;
        GPIO_InitStruct_rx.GPIO_Mode = GPIO_Mode_INPUT;
        GPIO_Init((uint32_t *)GPIOA, &GPIO_InitStruct_rx);
    }
	/* 无线模组串口 */
    else if(uart_name == UART1)
    {
        GPIO_InitStruct_tx.GPIO_Pin = GPIO_Pin_3;
        GPIO_InitStruct_tx.GPIO_Mode = GPIO_Mode_OUTPUT_CMOS;
        GPIO_Init( (uint32_t *)GPIOB, &GPIO_InitStruct_tx);

        GPIO_InitStruct_rx.GPIO_Pin = GPIO_Pin_13;
        GPIO_InitStruct_rx.GPIO_Mode = GPIO_Mode_INPUT;
        GPIO_Init((uint32_t *)GPIOA, &GPIO_InitStruct_rx);
    }

	/* 红外串口 */
    if(uart_name == UART2)
    {
        GPIO_InitStruct_tx.GPIO_Pin = GPIO_Pin_4;
        GPIO_InitStruct_tx.GPIO_Mode = GPIO_Mode_OUTPUT_CMOS;
        GPIO_Init( (uint32_t *)GPIOB, &GPIO_InitStruct_tx);

        GPIO_InitStruct_rx.GPIO_Pin = GPIO_Pin_14;
        GPIO_InitStruct_rx.GPIO_Mode = GPIO_Mode_INPUT;
        GPIO_Init((uint32_t *)GPIOA, &GPIO_InitStruct_rx);
    }

	
	/* 计量芯片串口 */
    else if(uart_name == UART5)
    {
        GPIO_InitStruct_tx.GPIO_Pin = GPIO_Pin_7;
        GPIO_InitStruct_tx.GPIO_Mode = GPIO_Mode_OUTPUT_CMOS;
        GPIO_Init( (uint32_t *)GPIOB, &GPIO_InitStruct_tx);

        GPIO_InitStruct_rx.GPIO_Pin = GPIO_Pin_1;
        GPIO_InitStruct_rx.GPIO_Mode = GPIO_Mode_INPUT;
        GPIO_Init((uint32_t *)GPIOB, &GPIO_InitStruct_rx);
    }
}

void uart_interrupt_IRQn_init(UART_TypeDef *uart_name, IRQn_Type	temp)
{
    if(uart_name == UART0)
    {
        temp = UART0_IRQn;
    }
    else if(uart_name == UART1)
    {
        temp = UART1_IRQn;
    }
    else if(uart_name == UART2)
    {
        temp = UART2_IRQn;
    }
    else if(uart_name == UART4)
    {
        temp = UART4_IRQn;
    }
    else if(uart_name == UART5)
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
    uart_gpio_init(uart_name);

    if(uart_name == UART0)
    {
        interrupt_IRQn = UART0_IRQn;
    }
    else if(uart_name == UART1)
    {
        interrupt_IRQn = UART1_IRQn;
    }
    else if(uart_name == UART2)
    {
        interrupt_IRQn = UART2_IRQn;
    }
    else if(uart_name == UART4)
    {
        interrupt_IRQn = UART4_IRQn;
    }
    else if(uart_name == UART5)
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


//	  /* Enable UART5 transmit error interrupt(transmit overrun) */
//  UART_INTConfig(UART5, UART_INT_TXOV, ENABLE);
//  /* Enable DMA NVIC interrupt */
//  NVIC_ClearPendingIRQ(UART5_IRQn);
//  NVIC_EnableIRQ(UART5_IRQn);


    switch (uart_int_en)
    {

        case UART_INT_RX:
            UART_INTConfig(uart_name, UART_INT_RX, ENABLE);
            UART_ClearINTStatus(uart_name, UART_INTSTS_Msk);
            CORTEX_SetPriority_ClearPending_EnableIRQ(interrupt_IRQn, 3);
            break;

        case UART_INT_TXDONE:
            UART_INTConfig(uart_name, UART_INT_TXDONE, ENABLE);
            UART_ClearINTStatus(uart_name, UART_INTSTS_Msk);
            CORTEX_SetPriority_ClearPending_EnableIRQ(interrupt_IRQn, 3);
            break;

        case UART_INT_Msk:
            UART_INTConfig(uart_name, UART_INT_RX, ENABLE);
            UART_INTConfig(uart_name, UART_INT_TXDONE, ENABLE);
            UART_ClearINTStatus(uart_name, UART_INTSTS_Msk);
            CORTEX_SetPriority_ClearPending_EnableIRQ(interrupt_IRQn, 3);
            break;

        default:
            UART_ClearINTStatus(uart_name, UART_INTSTS_Msk);
            break;
    }
}
/*****************************************************************************************************
函数名称：	void pc_usart_rx_irq(void)
函数功能：	对USART接收中断服务程序
输入参数：	无
返回参数：	无
******************************************************************************************************/
// 基表AT指令接收
void elc_usart_rx_byte(uint8_t res)
{
    if ((ELC_USART_RX_STA & 0x8000) == 0) //接收未完成
	{
        if (ELC_USART_RX_STA & 0x4000) //接收到了'\r'
        {
            if (res != '\n')
                ELC_USART_RX_STA = 0; //接收错误,重新开始
            else
                ELC_USART_RX_STA |= 0x8000; //接收完成了
		}
        else //还没收到'\r'
        {
            if (res == '\r')
                ELC_USART_RX_STA |= 0x4000;
            else
            {
                ELC_USART_RX_BUF[ELC_USART_RX_STA & 0X3FFF] = res;
                ELC_USART_RX_STA++;

                if (ELC_USART_RX_STA > (ELC_USART_REC_LEN - 1))
                    ELC_USART_RX_STA = 0; //接收数据错误,重新开始接收
            }
        }
    }
}
// 通讯板AT指令接收
void pc_usart_rx_byte(uint8_t res)
{
    if ((PC_USART_RX_STA & 0x8000) == 0) //接收未完成
	{
        if (PC_USART_RX_STA & 0x4000) //接收到了'\r'
        {
            if (res != '\n')
                PC_USART_RX_STA = 0; //接收错误,重新开始
            else
                PC_USART_RX_STA |= 0x8000; //接收完成了
		}
        else //还没收到'\r'
        {
            if (res == '\r')
                PC_USART_RX_STA |= 0x4000;
            else
            {
                PC_USART_RX_BUF[PC_USART_RX_STA & 0X3FFF] = res;
                PC_USART_RX_STA++;

                if (PC_USART_RX_STA > (PC_USART_REC_LEN - 1))
                    PC_USART_RX_STA = 0; //接收数据错误,重新开始接收
			}
        }
    }
}


/* 485串口 */
void uart0_SendBuf(uint8_t *buff, uint8_t len)
{
    GPIO_WriteBit((uint32_t *)GPIOE, GPIO_Pin_1, 1);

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

    Delay_ms(100);
    GPIO_WriteBit((uint32_t *)GPIOE, GPIO_Pin_1, 0);
}


void uart0_SendData(uint8_t ch)
{
    if (uart0_tx_wp == uart0_tx_rp)
    {
        UART_SendData(UART0, ch); // Write first char directly to the UART SFR
    }
    else
    {
        uart0_tx[uart0_tx_wp] = ch;
        uart0_tx_wp = (uart0_tx_wp + 1) % uart_sendbuf_max;
    }
}




uint8_t cnt = 0;
uint8_t uart_buf1[1];
uint8_t flag = 0;
void UART0_IRQHandler() 
{
    static uint8_t data;

    if (UART_GetINTStatus(UART0, UART_INTSTS_RX))
    {
        UART_ClearINTStatus(UART0, UART_INTSTS_RX);

        data = UART_ReceiveData(UART0);
        checkmater_process(data);

        if(flag == 1)
        {
            if(data == 0x06)
            {
                timeout_counter = 0;
                memcpy(uart_buf1, &data, 1);
            }

        }
        else if(flag == 0)
        {
            DLMS62056_REV(data);
        }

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



/*  无线模组串口 */
void uart1_sendbuf(uint8_t *buff, uint8_t len)
{
	// 无线串口接收到数据过再发送	或者AT透传指令也发送
//	if (uart1_rec_flag == 1)
//	{
		if(len)
		{
			// 4G透传协议要去掉校验，不然平台解析不了
			#if(communication_type_4G)
			for (uint8_t j = 0; j < len; j ++)
			{
				buff[j] =  trans_data_bit8(buff[j]);
			}
			#endif

			
			if (uart1_tx_wp == uart1_tx_rp)	
			{
				for (uint8_t i = 1; i < len; i++)
				{
					uart1_tx[uart1_tx_wp] = buff[i];
					uart1_tx_wp = (uart1_tx_wp + 1) % uart_sendbuf_max;
				}
				UART_SendData(UART1, buff[0]);
			}
			else
			{
				for (uint8_t i = 0; i < len; i++)
				{
					uart1_tx[uart1_tx_wp] = buff[i];
					uart1_tx_wp = (uart1_tx_wp + 1) % uart_sendbuf_max;
				}
			}
		}
//	}
}

void uart1_SendData(uint8_t ch)
{
    if (uart1_tx_wp == uart1_tx_rp)// if (uart2_tx_cnt == 0)
    {
        UART_SendData(UART1, ch); // Write first char directly to the UART SFR
//        uart2_tx_cnt++;
    }
    else
    {
        uart1_tx[uart1_tx_wp] = ch;
        uart1_tx_wp = (uart1_tx_wp + 1) % uart_sendbuf_max;
//        uart2_tx_cnt++;
    }
	
}

uint8_t temp[200];
static uint8_t tempcnt = 0;
// UART1_IRQHandler中断服务函数 
void UART1_IRQHandler() 
{
	static uint8_t data;

	// 接收中断
    if (UART_GetINTStatus(UART1, UART_INTSTS_RX))
    {
		uart1_rec_flag = 1;	
		data = UART_ReceiveData(UART1);	
		
			#if (communication_type_LORA)
			elc_usart_rx_byte(data);
			#endif
			
			// 平台发送过来的数据是不带偶校验的，要增加偶校验，不然基表解析不了
			#if (communication_type_4G)
			uint8_t even_data = add_even_parity(data);
			if(flag == 1)
			{
				//等待分包
				if(data == 0x06)
				{
					//正常分包
					timeout_counter = 0;
					memcpy(uart_buf1, &even_data, 1);
				}
			}
			else if(flag == 0)
			{
				DLMS62056_REV(even_data);
			}
			uart2_SendData(even_data);
			#endif
			
				uart2_SendData(data);
        UART_ClearINTStatus(UART1, UART_INTSTS_RX);
	} 
	else
	{
		UART_ClearFlag(UART1, UART_FLAG_TXDONE);
		
		if (uart1_tx_wp != uart1_tx_rp)
		{
			UART_SendData(UART1, uart1_tx[uart1_tx_rp]);
			uart1_tx_rp = (uart1_tx_rp + 1) % uart_sendbuf_max;
		}
	}
}

/* 红外串口 */
void uart2_SendData(uint8_t ch)
{
    if (uart2_tx_wp == uart2_tx_rp)// if (uart2_tx_cnt == 0)
    {
        UART_SendData(UART2, ch); // Write first char directly to the UART SFR
//        uart2_tx_cnt++;
    }
    else
    {
        uart2_tx[uart2_tx_wp] = ch;
        uart2_tx_wp = (uart2_tx_wp + 1) % uart_sendbuf_max;
//        uart2_tx_cnt++;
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



void UART2_IRQHandler(void)
{
    if (UART_GetINTStatus(UART2, UART_INTSTS_RX))
    {
        uint8_t data;
        UART_ClearINTStatus(UART2, UART_INTSTS_RX);
        data = UART_ReceiveData(UART2);
		
		pc_usart_rx_byte(data);
        checkmater_process(data);
		
        if(flag == 1)
        {
            //等待分包
            if(data == 0x06)
            {
                //正常分包
                timeout_counter = 0;
                memcpy(uart_buf1, &data, 1);
            }
        }
        else if(flag == 0)
        {
            DLMS62056_REV(data);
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


/* 计量模组串口 */ 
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
        UART_SendData(UART5, ch); // Write first char directly to the UART SFR
    }
    else
    {
        uart5_tx[uart5_tx_wp] = ch;
        uart5_tx_wp = (uart5_tx_wp + 1) % uart_sendbuf_max;
    }
}



void UART5_IRQHandler(void)
{

    if(UART5->INTSTS & BIT5)	//发送完成
	{
        UART5->INTSTS = BIT5;	//写1清零
//		  uint8_t c[1]={0x88};
//      uart1_sendbuf(c,1);
        Uart5_Transmit();

    }

    if(UART5->INTSTS & BIT1)	//接收完成
    {
        UART5->INTSTS = BIT1;	//写1清零
//    		uint8_t c[1]={0x33};
//              uart1_sendbuf(c,1);
        Uart5_Receive();
    }
}


void usart_init(void)
{
    if(MainData.em_special.changnei == 0x01)
    {
        uart_init(UART0, 2400, UART_FIRSTBIT_LSB, UART_MODE_Msk, UART_PARITY_EVEN, UART_WORDLEN_9B, UART_INT_Msk); //485通讯口
        uart0_tx_wp = 0;
        uart0_tx_rp = 0;

        uart_init(UART2, 2400, UART_FIRSTBIT_LSB, UART_MODE_Msk, UART_PARITY_EVEN, UART_WORDLEN_9B, UART_INT_Msk); //红外通讯口
        uart2_tx_wp = 0;
        uart2_tx_rp = 0;

    }
    else
    {
        uart_init(UART0, 9600, UART_FIRSTBIT_LSB, UART_MODE_Msk, UART_PARITY_NONE, UART_WORDLEN_8B, UART_INT_Msk); //485通讯口
        uart0_tx_wp = 0;
        uart0_tx_rp = 0;

        uart_init(UART2, 9600, UART_FIRSTBIT_LSB, UART_MODE_Msk, UART_PARITY_NONE, UART_WORDLEN_8B, UART_INT_Msk); //红外通讯口
        uart2_tx_wp = 0;
        uart2_tx_rp = 0;
    }

    product_process(3, 1001, 1); //检测状态变更
	
    uart_init(UART1, 2400, UART_FIRSTBIT_LSB, UART_MODE_Msk, UART_PARITY_EVEN, UART_WORDLEN_9B, UART_INT_Msk); // 无线模组
    uart1_tx_wp = 0;
    uart1_tx_rp = 0;

}

//void pc_printf(const char *format, ...)
//{
//        va_list vp;

////        if (PC_Debug)
//        {
//                va_start(vp, format);
//                vprintf(format, vp);
//                va_end(vp);
//        }
//}

