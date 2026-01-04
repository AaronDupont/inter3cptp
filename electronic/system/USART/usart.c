/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■usart.c
****摘    要：■串口模块
******************************************************************************************************/

#include "main.h"



/****************串口缓存初始化***********************/

uint8_t uart_choose;
uint16_t DLMS_RECV_STA = 0;


dlms_rx_t dlms_rx = {0}; // dlms协议使用到的数组
dlms_write_setting_t dlms_write_setting = {0};

// 红外
uint16_t uart_infrared_tx_wp = 0, uart_infrared_tx_rp = 0;
static uint8_t uart_infrared_tx[uart_sendbuf_max] = {0};

/* 基表AT缓存 */
uint8_t PC_USART_RX_BUF[PC_USART_REC_LEN];
uint16_t PC_USART_RX_STA = 0;

// 485
uint16_t uart_485_tx_wp = 0, uart_485_tx_rp = 0;
static uint8_t uart_485_tx[uart_sendbuf_max] = {0};

// 通讯模组
uint16_t uart_mz_tx_wp = 0, uart_mz_tx_rp = 0;
static uint8_t uart_mz_tx[uart_sendbuf_max] = {0};

// IC卡
uint8_t uart_ic_tx_wp = 0, uart_ic_tx_rp = 0;
static uint8_t uart_ic_tx[uart_sendbuf_max] = {0};

//// 计量串口
//uint8_t uart_jl_tx_wp = 0, uart_jl_tx_rp = 0;
//static uint8_t uart_jl_tx[uart_sendbuf_max] = {0};


void uart_gpio_init(UART_Type *uart_name)
{
    GPIO_InitType GPIO_InitStruct_tx;
    GPIO_InitType GPIO_InitStruct_rx;

    // IC卡
    // TX PB2
    // RX PA12
    if (uart_name == UART0)
    {
        GPIO_InitStruct_tx.GPIO_Pin = GPIO_Pin_2;
        GPIO_InitStruct_tx.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;
        GPIOBToF_Init(GPIOB, &GPIO_InitStruct_tx);

        GPIO_InitStruct_rx.GPIO_Pin = GPIO_Pin_12;
        GPIO_InitStruct_rx.GPIO_Mode = GPIO_MODE_INPUT;
        GPIOA_Init(GPIOA, &GPIO_InitStruct_rx);
    }
    // 通讯模组
    // TX PB3
    // RX PA13
    else if (uart_name == UART1)
    {
        GPIO_InitStruct_tx.GPIO_Pin = GPIO_Pin_3;
        GPIO_InitStruct_tx.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;
        GPIOBToF_Init(GPIOB, &GPIO_InitStruct_tx);

        GPIO_InitStruct_rx.GPIO_Pin = GPIO_Pin_13;
        GPIO_InitStruct_rx.GPIO_Mode = GPIO_MODE_INPUT;
        GPIOA_Init(GPIOA,  &GPIO_InitStruct_rx);
    }
    // 红外
    // PB4
    // PA14
    else if (uart_name == UART2)
    {
        GPIO_InitStruct_tx.GPIO_Pin = UART_INFRARED_TX_GPIO_PIN;
        GPIO_InitStruct_tx.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;
        GPIOBToF_Init(UART_INFRARED_TX_GPIO_TYPE, &GPIO_InitStruct_tx);

        GPIO_InitStruct_rx.GPIO_Pin = UART_INFRARED_RX_GPIO_PIN;
        GPIO_InitStruct_rx.GPIO_Mode = GPIO_MODE_INPUT;
        GPIOA_Init(UART_INFRARED_RX_GPIO_TYPE, &GPIO_InitStruct_rx);
    }
    // 485
    // PB6
    // PB0
    else if(uart_name == UART4)
    {
        GPIO_InitStruct_tx.GPIO_Pin = UART_485_TX_GPIO_PIN;
        GPIO_InitStruct_tx.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;
        GPIOBToF_Init( UART_485_TX_GPIO_TYPE, &GPIO_InitStruct_tx);

        GPIO_InitStruct_rx.GPIO_Pin = UART_485_RX_GPIO_PIN;
        GPIO_InitStruct_rx.GPIO_Mode = GPIO_MODE_INPUT;
        GPIOBToF_Init(UART_485_RX_GPIO_TYPE, &GPIO_InitStruct_rx);


    }
    else if (uart_name == UART5)   // 计量芯片通讯串口
    {
        GPIO_InitStruct_tx.GPIO_Pin = UART_jl_TX_GPIO_PIN;
        GPIO_InitStruct_tx.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;
        GPIOBToF_Init(UART_jl_TX_GPIO_TYPE, &GPIO_InitStruct_tx);

        GPIO_InitStruct_rx.GPIO_Pin = UART_jl_RX_GPIO_PIN;
        GPIO_InitStruct_rx.GPIO_Mode = GPIO_MODE_INPUT;
        GPIOBToF_Init(UART_jl_RX_GPIO_TYPE, &GPIO_InitStruct_rx);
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
 * @param uart_int_en 中断使能：/UART_INT_NONE/UART_INT_RX/UART_INT_TXDONE/UART_INT_TXRX
 * @return 无
 */
void uart_init(UART_Type *uart_name, uint32_t baudrate, uint32_t FirstBit, uint32_t mode, uint32_t Parity,
               uint32_t uart_int_en)
{
    UART_InitType UART_InitStruct;
    IRQn_Type	interrupt_IRQn;
    uart_gpio_init(uart_name);

    if (uart_name == UART0)
    {
        interrupt_IRQn = UART0_IRQn;
    }
    else if (uart_name == UART1)
    {
        interrupt_IRQn = UART1_IRQn;
    }
    else if (uart_name == UART2)
    {
        interrupt_IRQn = UART2_IRQn;
    }
    else if (uart_name == UART4)
    {
        interrupt_IRQn = UART4_IRQn;
    }
    else if (uart_name == UART5)
    {
        interrupt_IRQn = UART5_IRQn;
    }

    UART_DeInit(uart_name);
    UART_InitStruct.Baudrate = baudrate;
    UART_InitStruct.FirstBit = FirstBit;
    UART_InitStruct.Mode = mode;
    UART_InitStruct.Parity = Parity;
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


// ic卡串口发送数据字符串函数
void uart_ic_sendBuf(uint8_t *buff, uint8_t len)
{
//    if (len)
//    {
//        if (uart_ic_tx_wp == uart_ic_tx_rp)  // 如果处于收发位置一致
//        {
//            for (uint8_t i = 1; i < len; i++)  // 将 除了第一个字节 以外的数据,存入发送缓冲区
//            {
//                uart_ic_tx[uart_ic_tx_wp] = buff[i];
//                uart_ic_tx_wp = (uart_ic_tx_wp + 1) % uart_sendbuf_max;
//            }

//            UART_SendData(UART0, buff[0]);// 发送第一个字节
//        }
//        else    // 发送位置不处于同一个位置
//        {
//            for (uint8_t i = 0; i < len; i++)  // 将全部字节存入缓冲区
//            {
//                uart_ic_tx[uart_ic_tx_wp] = buff[i];
//                uart_ic_tx_wp = (uart_ic_tx_wp + 1) % uart_sendbuf_max;
//            }
//        }
//    }
}

// ic卡串口发送单字节
void uart_ic_sendData(uint8_t ch)
{
//    if (uart_ic_tx_wp == uart_ic_tx_rp)  // 发送接受位置一致
//    {
//        UART_SendData(UART0, ch); // Write first char directly to the UART SFR
//    }
//    else    // 如果还有数据没发完, 先不发,  存入待发缓冲区
//    {
//        uart_ic_tx[uart_ic_tx_wp] = ch;
//        uart_ic_tx_wp = (uart_ic_tx_wp + 1) % uart_sendbuf_max;
//    }
}

// ic卡中断服务函数(uart0)
void UART0_IRQHandler(void)
{
//    static uint8_t data;

//    if (UART_GetINTStatus(UART0, UART_INTSTS_RX))  // 接收完成处理
//    {
//        UART_ClearINTStatus(UART0, UART_INTSTS_RX);
//        uart_choose = uart_ic;

//
//        data = UART_ReceiveData(UART0);
//		s50ic_recv_byte(data);
//    }
//    else if (UART_GetINTStatus(UART0, UART_INTSTS_TXDONE))   // 发送完成处理
//    {
//        UART_ClearFlag(UART0, UART_FLAG_TXDONE);

//        if (uart_ic_tx_wp != uart_ic_tx_rp)
//        {
//            UART_SendData(UART0, uart_ic_tx[uart_ic_tx_rp]);
//            uart_ic_tx_rp = (uart_ic_tx_rp + 1) % uart_sendbuf_max;
//        }
//    }
}


// hplc发送数据字符串函数
void uart_mz_sendBuf(uint8_t *buff, uint16_t len)
{
    if (len)
    {
        if (uart_mz_tx_wp == uart_mz_tx_rp)  // 如果处于收发位置一致
        {
            for (uint16_t i = 1; i < len; i++)  // 将 除了第一个字节 以外的数据,存入发送缓冲区
            {
                uart_mz_tx[uart_mz_tx_wp] = buff[i];
                uart_mz_tx_wp = (uart_mz_tx_wp + 1) % uart_sendbuf_max;
            }

            UART_SendData(UART1, buff[0]);// 发送第一个字节
        }
        else    // 发送位置不处于同一个位置
        {
            for (uint16_t i = 0; i < len; i++)  // 将全部字节存入缓冲区
            {
                uart_mz_tx[uart_mz_tx_wp] = buff[i];
                uart_mz_tx_wp = (uart_mz_tx_wp + 1) % uart_sendbuf_max;
            }
        }
    }
}

// hplc发送单字节
void uart_mz_sendData(uint8_t ch)
{
    if (uart_mz_tx_wp == uart_mz_tx_rp)  // 发送接受位置一致
    {
        UART_SendData(UART1, ch); // Write first char directly to the UART SFR
    }
    else    // 如果还有数据没发完, 先不发,  存入待发缓冲区
    {
        uart_mz_tx[uart_mz_tx_wp] = ch;
        uart_mz_tx_wp = (uart_mz_tx_wp + 1) % uart_sendbuf_max;
    }
}


// hplc串口

/**
  * @brief  This function handles UART1 interrupt request.
  * @param  None
  * @retval None
  */
void UART1_IRQHandler(void)
{
    static uint8_t data;

    if (UART_GetINTStatus(UART1, UART_INTSTS_RX))  // 接收完成处理
    {
        UART_ClearINTStatus(UART1, UART_INTSTS_RX);
        uart_choose = uart_hplc;

        data = UART_ReceiveData(UART1);

        DLMS_RECV(data);
        ota_enter(data);

    }
    else if (UART_GetINTStatus(UART1, UART_INTSTS_TXDONE))   // 发送完成处理
    {
        UART_ClearFlag(UART1, UART_FLAG_TXDONE);

        if (uart_mz_tx_wp != uart_mz_tx_rp)
        {
            UART_SendData(UART1, uart_mz_tx[uart_mz_tx_rp]);
            uart_mz_tx_rp = (uart_mz_tx_rp + 1) % uart_sendbuf_max;
        }
    }
}





// 红外发送数据字符串函数
void uart_infrared_sendBuf(uint8_t *buff, uint16_t len)
{
    if (len)
    {
        if (uart_infrared_tx_wp == uart_infrared_tx_rp)  // 如果处于收发位置一致
        {
            for (uint16_t i = 1; i < len; i++)  // 将 除了第一个字节 以外的数据,存入发送缓冲区
            {
                uart_infrared_tx[uart_infrared_tx_wp] = buff[i];
                uart_infrared_tx_wp = (uart_infrared_tx_wp + 1) % uart_sendbuf_max;
            }

            UART_SendData(UART2, buff[0]);// 发送第一个字节

        }
        else    // 发送位置不处于同一个位置
        {
            for (uint16_t i = 0; i < len; i++)  // 将全部字节存入缓冲区
            {
                uart_infrared_tx[uart_infrared_tx_wp] = buff[i];
                uart_infrared_tx_wp = (uart_infrared_tx_wp + 1) % uart_sendbuf_max;
            }
        }
    }
}

// 红外发送单字节
void uart_infrared_sendData(uint8_t ch)
{
    if (uart_infrared_tx_wp == uart_infrared_tx_rp)  // 发送接受位置一致
    {
        UART_SendData(UART2, ch); // Write first char directly to the UART SFR
    }
    else    // 如果还有数据没发完, 先不发,  存入待发缓冲区
    {
        uart_infrared_tx[uart_infrared_tx_wp] = ch;
        uart_infrared_tx_wp = (uart_infrared_tx_wp + 1) % uart_sendbuf_max;
    }
}

// 基表的AT接收处理
void pc_usart_rx_byte(uint8_t res)
{
    if ((PC_USART_RX_STA & 0x8000) == 0) //接收未完成
    {
        if (PC_USART_RX_STA & 0x4000) //接收到了'\r'
        {
            if (res != '\n')
            {
                PC_USART_RX_STA = 0; //接收错误,重新开始
            }
            else
            {
                PC_USART_RX_STA |= 0x8000; //接收完成了
                gui_op_Event |= FLAG_OP_AT_FLAG;
            }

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


void UART2_IRQHandler(void) // 红外中断服务函数(uart2)
{
    static uint8_t data;

    if (UART_GetINTStatus(UART2, UART_INTSTS_RX))  // 接收完成处理
    {
        UART_ClearINTStatus(UART2, UART_INTSTS_RX);
        uart_choose = uart_infred;
        data = UART_ReceiveData(UART2);
        checkmater_process(data);		// 校表
        pc_usart_rx_byte(data);			// AT
        DLMS_RECV(data);				// DLMS
        ota_enter(data);				// OTA

    }
    else if (UART_GetINTStatus(UART2, UART_INTSTS_TXDONE))   // 发送完成处理
    {
        UART_ClearFlag(UART2, UART_FLAG_TXDONE);

        if (uart_infrared_tx_wp != uart_infrared_tx_rp)
        {
            UART_SendData(UART2, uart_infrared_tx[uart_infrared_tx_rp]);
            uart_infrared_tx_rp = (uart_infrared_tx_rp + 1) % uart_sendbuf_max;
        }
    }
}




// 485发送字符串
void uart_485_sendbuf(uint8_t *buff, uint16_t len)
{
    if (len)
    {
        if (uart_485_tx_wp == uart_485_tx_rp)
        {
            for (uint16_t i = 1; i < len; i++)
            {
                uart_485_tx[uart_485_tx_wp] = buff[i];
                uart_485_tx_wp = (uart_485_tx_wp + 1) % uart_sendbuf_max;
            }

            UART_SendData(UART4, buff[0]);
        }
        else
        {
            for (uint16_t i = 0; i < len; i++)
            {
                uart_485_tx[uart_485_tx_wp] = buff[i];
                uart_485_tx_wp = (uart_485_tx_wp + 1) % uart_sendbuf_max;
            }
        }
    }
}

void uart4_sendData(uint8_t ch)
{
    if (uart_485_tx_wp == uart_485_tx_rp)   // if (uart2_tx_cnt == 0)
    {
        UART_SendData(UART4, ch); // Write first char directly to the UART SFR
    }
    else
    {
        uart_485_tx[uart_485_tx_wp] = ch;
        uart_485_tx_wp = (uart_485_tx_wp + 1) % uart_sendbuf_max;
    }
}


void UART4_IRQHandler() // UART4_IRQHandler中断服务函数  485通信
{
    if (UART_GetINTStatus(UART4, UART_INTSTS_RX))
    {
        uint8_t data;
        UART_ClearINTStatus(UART4, UART_INTSTS_RX);
        uart_choose = uart_485;
        data = UART_ReceiveData(UART4);

        checkmater_process(data);
        DLMS_RECV(data);

    }
    else     // if (UART_GetINTStatus(UART2, UART_INTSTS_TXDONE))
    {
        UART_ClearFlag(UART4, UART_FLAG_TXDONE);

        if (uart_485_tx_wp != uart_485_tx_rp)
        {
            UART_SendData(UART4, uart_485_tx[uart_485_tx_rp]);
            uart_485_tx_rp = (uart_485_tx_rp + 1) % uart_sendbuf_max;
        }
    }
}






void uart_jl_sendbuf(uint8_t *buff, uint16_t len)
{
//    if (len)
//    {
//        if (uart_jl_tx_wp == uart_jl_tx_rp)
//        {
//            for (uint8_t i = 1; i < len; i++)
//            {
//                uart_jl_tx[uart_jl_tx_wp] = buff[i];
//                uart_jl_tx_wp = (uart_jl_tx_wp + 1) % uart_sendbuf_max;
//            }

//            UART_SendData(UART5, buff[0]);
//        }
//        else
//        {
//            for (uint8_t i = 0; i < len; i++)
//            {
//                uart_jl_tx[uart_jl_tx_wp] = buff[i];
//                uart_jl_tx_wp = (uart_jl_tx_wp + 1) % uart_sendbuf_max;
//            }
//        }
//    }
}

void uart_jl_SendData(uint8_t ch)
{
//    if (uart_jl_tx_wp == uart_jl_tx_rp)
//    {
//        UART_SendData(UART5, ch); // Write first char directly to the UART SFR
//    }
//    else
//    {
//        uart_jl_tx[uart_jl_tx_wp] = ch;
//        uart_jl_tx_wp = (uart_jl_tx_wp + 1) % uart_sendbuf_max;
//    }
}


// 计量通讯串口中断
void UART5_IRQHandler(void)
{
//    if (UART_GetINTStatus(UART5, UART_FLAG_TXDONE))
//    {
//        UART_ClearFlag(UART5, UART_FLAG_TXDONE);
//        Uart5_Transmit();
//    }

//    if (UART_GetINTStatus(UART5, UART_INTSTS_RX))
//    {


//        UART_ClearINTStatus(UART5, UART_INTSTS_RX);
//        Raccoon_UartReceive();
//    }
}


void usart_init(void)
{
    if (MainData.em_special.changnei == 0x01)
    {
        uart_init(UART2, 2400, UART_FIRSTBIT_LSB, UART_MODE_Msk, UART_PARITY_EVEN, UART_INT_Msk); //红外通讯口
        uart_infrared_tx_wp = 0;
        uart_infrared_tx_rp = 0;

        uart_init(UART4, 2400, UART_FIRSTBIT_LSB, UART_MODE_Msk, UART_PARITY_EVEN, UART_INT_Msk); //485通讯口
        uart_485_tx_wp = 0;
        uart_485_tx_rp = 0;
    }
    else
    {

        uart_init(UART2, 9600, UART_FIRSTBIT_LSB, UART_MODE_Msk, UART_PARITY_NONE, UART_INT_Msk); //红外通讯口
        uart_infrared_tx_wp = 0;
        uart_infrared_tx_rp = 0;

        uart_init(UART4, 9600, UART_FIRSTBIT_LSB, UART_MODE_Msk, UART_PARITY_NONE, UART_INT_Msk); //485通讯口
        uart_485_tx_wp = 0;
        uart_485_tx_rp = 0;
    }

//    uart_init(UART0, 9600, UART_FIRSTBIT_LSB, UART_MODE_Msk, UART_PARITY_NONE, UART_INT_Msk); // IC卡
//    uart_ic_tx_wp = 0;
//    uart_ic_tx_rp = 0;


    uart_init(UART1, 9600, UART_FIRSTBIT_LSB, UART_MODE_Msk, UART_PARITY_NONE, UART_INT_Msk); // 通讯模组
    uart_mz_tx_wp = 0;
    uart_mz_tx_rp = 0;
}

// 重新初始化串口处理函数
void Reinit_usart_Event_Proc(void)
{
    if(uw_Delay_uart_1ms == 0) // 等待延迟时间到了,再重新初始化串口
    {
        log_print(LL_ALL, "reinit uart");
        Delay_ms(10);
        usart_init();
        gui_delay_handle_Event &= ~FLAG_DELAY_UART_REINIT;// 清空uart重置标记
    }

}


// 选择不同串口发送数据
void dlms_uart_send_data(uint8_t * send_data, uint16_t send_len)
{
    switch (uart_choose)
    {
        case uart_infred:
            uart_infrared_sendBuf(send_data, send_len);
            break;

        case uart_485:
            uart_485_sendbuf(send_data, send_len);
            break;

        case uart_hplc:
            uart_mz_sendBuf(send_data, send_len);
            break;

        default:
            break;
    }
}

/*****************************************************************************************************
函数名称：	void dlms_recv_byte(uint8_t data)
函数功能：	DLMS接收数据
输入参数：	无
返回参数：	无
******************************************************************************************************/
static void dlms_hdlc_recv_byte(uint8_t data)
{
    static uint8_t flag = 0;
    static uint16_t len = 0;

    if (data == 0x7E)
    {
        flag++;

        if (DLMS_RECV_STA > 0 && DLMS_RECV_STA < 7)
        {
            flag--;
        }
        else if (flag > 1 && DLMS_RECV_STA < len)
        {
            flag--;
        }
    }

    if (flag == 1 || flag == 2)
    {
        DLMS_RECV_STA++;

        if (DLMS_RECV_STA == 3)
        {
            len = data + 1;
        }

        bb_setUInt8(&data2, data); // 接受到的协议数据存入data2中
    }

    if (flag == 2)
    {
        flag = 0;
        DLMS_RECV_STA |= 0x8000;
//				log_print(LL_ALL , "dlms_recv_sta");
    }
}


void DLMS_RECV(uint8_t data)
{
    static uint8_t to_hdlc_state = 0;
    static uint8_t to_47_state = 0;

    if(MainData.communicate_info.dlms_support_protocol == DLMS_HDLC)
    {
        // hdlc 处理
        dlms_hdlc_recv_byte(data);

        switch(to_47_state)
        {
            case 0:
                if(data == 0x00 )
                {
                    to_47_state++;
                }
                else
                {
                    to_47_state = 0;
                }

                break;

            case 1:
                if(data == 0x01 )
                {
                    to_47_state++;
                }
                else
                {
                    to_47_state = 0;
                }

                break;

            case 2:
                if(data == 0x00 )
                {
                    to_47_state++;
                }
                else
                {
                    to_47_state = 0;
                }

                break;

            case 3:
                if(data == 0x10 )
                {
                    to_47_state++;
                }
                else
                {
                    to_47_state = 0;
                }

                break;

            case 4:
                if(data == 0x00 )
                {
                    to_47_state++;
                }
                else
                {
                    to_47_state = 0;
                }

                break;

            case 5:
                if(data == 0x01 )
                {
                    to_47_state++;
                }
                else
                {
                    to_47_state = 0;
                }

                break;

            case 6:
                if(data == 0x00 )
                {

                    MainData.communicate_info.dlms_support_protocol = DLMS_62056_47;
                    METER_DLMS_SERVER_INIT_SUC_FLAG = 0;
                    my_dlms_init();
                    to_47_state = 0;
                }
                else
                {
                    to_47_state = 0;
                }

                break;
        }

    }
    else if(MainData.communicate_info.dlms_support_protocol == DLMS_62056_47) 	// 47 处理
    {
        dlms_wrapper_recv_byte(data);

        switch(to_hdlc_state)
        {
            case 0:
                if(data == 0x7E )
                {
                    to_hdlc_state++;
                    uw_change_hdlc_1ms = 1000;
                }

                break;

            case 1:
                if(uw_change_hdlc_1ms == 0)
                {
                    to_hdlc_state = 0;
                }
                else
                {
                    if(data == 0x7e)
                    {
                        bb_clear(&data2);
                        MainData.communicate_info.dlms_support_protocol = DLMS_HDLC;
                        METER_DLMS_SERVER_INIT_SUC_FLAG = 0;

                        my_dlms_init();
                        to_hdlc_state = 0;
                    }
                }

                break;
        }
    }
    else
    {
        dlms_wrapper_recv_byte(data);

        switch(to_hdlc_state)
        {
            case 0:
                if(data == 0x7E )
                {
                    to_hdlc_state++;
                    uw_change_hdlc_1ms = 1000;
                }

                break;

            case 1:
                if(uw_change_hdlc_1ms == 0)
                {
                    to_hdlc_state = 0;
                }
                else
                {
                    if(data == 0x7e)
                    {
                        bb_clear(&data2);
                        MainData.communicate_info.dlms_support_protocol = DLMS_HDLC;
                        METER_DLMS_SERVER_INIT_SUC_FLAG = 0;

                        my_dlms_init();
                        to_hdlc_state = 0;
                    }
                }

                break;
        }
    }
}




