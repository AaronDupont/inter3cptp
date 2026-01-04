/*****************************************************************************************************
****��˾���ƣ��������Խ����ܿƼ����޹�˾
****�ļ����ƣ���myiic.c
****ժ    Ҫ�����Լ������IIC��������
****��	  �ߣ������
****��ϵ��ʽ����18651577416
****���¼�¼��
----20200507��1������HC32L196��
******************************************************************************************************/
#include "myiic.h"
#include "main.h"

/*****************************************************************************************************
�������ƣ�	void iic_delay(uint8_t us)
�������ܣ�	��iic����ʱ����
���������	uint8_t us		nopһ��
���ز�����	��
******************************************************************************************************/
void iic_delay_us(uint8_t us)
{

    volatile uint32_t i;

    for (i = 0; i < us; ++i)
    {
        __asm("NOP");  // No operation assembly instruction
        __asm("NOP");
        __asm("NOP");
        __asm("NOP");
        __asm("NOP");
        __asm("NOP");
        __asm("NOP");
        __asm("NOP");
        __asm("NOP");
        __asm("NOP");
        __asm("NOP");
        __asm("NOP");
        __asm("NOP");
//				__asm("NOP");
//				__asm("NOP");
//				__asm("NOP");
    }
}


//void iic_delay_ms(uint8_t ms)
//{
//
//	uint8_t i,j;

//	for(i = 0;j<=ms;i++)
//	{
//			if(bit_1msOn)
//			{
//				bit_1msOn = 0;
//				j++;
//			}
//	}
//}

/*****************************************************************************************************
�������ƣ�	void iic_gpio_init(void)
�������ܣ�	��iic��IO��������
���������	��
���ز�����	��
******************************************************************************************************/


GPIO_InitType GPIO_InitStruct_IIC_SDA;
GPIO_InitType GPIO_InitStruct_IIC_SCL;

void iic_gpio_init(void)
{

    GPIO_InitStruct_IIC_SCL.GPIO_Pin = IIC_SCL_Pin;
    GPIO_InitStruct_IIC_SCL.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;
    GPIOBToF_Init(IIC_SCL_Port, &GPIO_InitStruct_IIC_SCL);

    GPIO_InitStruct_IIC_SDA.GPIO_Pin = IIC_SDA_Pin;
    GPIO_InitStruct_IIC_SDA.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;
    GPIOBToF_Init( IIC_SDA_Port, &GPIO_InitStruct_IIC_SDA);

    IIC_SCL_HING;
    IIC_SDA_HING;
}

/*****************************************************************************************************
�������ƣ�	void iic_init(void)
�������ܣ�	�Է���IIC�Ķ˿ڽ��г�ʼ��
���������	��
���ز�����	��
******************************************************************************************************/
void myiic_init(void)
{
    iic_gpio_init();
    METER_IIC_INIT_FLAG = 1;
}

/*****************************************************************************************************
�������ƣ�	void iic_start(void)
�������ܣ�	����IIC��ʼ�ź�
���������	��
���ز�����	��
******************************************************************************************************/
void iic_start(void)
{
    IIC_SDA_SET_OUT; //sda�����
    IIC_SDA_HING;
    IIC_SCL_HING;
    iic_delay_us(5);	//5
    IIC_SDA_LOW; //START:when CLK is high,DATA change form high to low
    iic_delay_us(5);	//5
    IIC_SCL_LOW; //ǯסI2C���ߣ�׼�����ͻ��������
}

/*****************************************************************************************************
�������ƣ�	void iic_stop(void)
�������ܣ�	����IICֹͣ�ź�
���������	��
���ز�����	��
******************************************************************************************************/
void iic_stop(void)
{
    IIC_SDA_SET_OUT; //sda�����
    IIC_SCL_LOW;
    IIC_SDA_LOW; //STOP:when CLK is high DATA change form low to high
    iic_delay_us(1);
    IIC_SCL_HING;
    iic_delay_us(5);
    IIC_SDA_HING; //����I2C���߽����ź�
    iic_delay_us(5);
}

/*****************************************************************************************************
�������ƣ�	uint8_t iic_wait_ack(void)
�������ܣ�	�ȴ�IICӦ���źŵ���
���������	��
���ز�����	1������Ӧ��ʧ��
--------	0������Ӧ��ɹ�
******************************************************************************************************/
uint8_t iic_wait_ack(void)
{
    uint8_t ucErrTime = 0;

    IIC_SDA_SET_IN; //SDA����Ϊ����
    IIC_SDA_HING;
    iic_delay_us(1);
    IIC_SCL_HING;
    iic_delay_us(1);

    while (IIC_SDA_READ)
    {
        ucErrTime++;

        if (ucErrTime > 250)
        {
            iic_stop();
            return 1;
        }
    }

    IIC_SCL_LOW; //ʱ�����0
    return 0;
}

/*****************************************************************************************************
�������ƣ�	void iic_ack(void)
�������ܣ�	����IIC��ACKӦ��
���������	��
���ز�����	��
******************************************************************************************************/
void iic_ack(void)
{
    IIC_SDA_SET_OUT;
    IIC_SCL_LOW;
    IIC_SDA_LOW;
    iic_delay_us(1);	//2
    IIC_SCL_HING;
    iic_delay_us(1);	//5
    IIC_SCL_LOW;
}

/*****************************************************************************************************
�������ƣ�	void iic_nack(void)
�������ܣ�	������IIC��ACKӦ��
���������	��
���ز�����	��
******************************************************************************************************/
void iic_nack(void)
{
    IIC_SDA_SET_OUT;
    IIC_SCL_LOW;
    IIC_SDA_HING;
    iic_delay_us(1);	//2
    IIC_SCL_HING;
    iic_delay_us(1);	//5
    IIC_SCL_LOW;
}

/*****************************************************************************************************
�������ƣ�	void iic_send_byte(uint8_t txd)
�������ܣ�	IIC����һ���ֽ�
���������	uint8_t txd	�ֽ�����
���ز�����	��
******************************************************************************************************/
void iic_send_byte(uint8_t txd)
{
    uint8_t t;
    IIC_SDA_SET_OUT;
    IIC_SCL_LOW; //����ʱ�ӿ�ʼ���ݴ���
    iic_delay_us(1);	//2

    for (t = 0; t < 8; t++)
    {
        if (txd & 0x80)
            IIC_SDA_HING;
        else
            IIC_SDA_LOW;

        txd <<= 1;

        IIC_SCL_HING;
        iic_delay_us(1);	//2
        IIC_SCL_LOW;
        iic_delay_us(1);	//2
    }
}

/*****************************************************************************************************
�������ƣ�	uint8_t iic_read_byte(uint8_t ack)
�������ܣ�	IIC��ȡ1���ֽ�
���������	uint8_t ack	Ӧ���־
--------	ack=1ʱ������ACK
--------	ack=0ʱ������nACK
���ز�����	��ȡ���ֽ�����
******************************************************************************************************/
uint8_t iic_read_byte(uint8_t ack)
{
    uint8_t i, receive = 0;
    IIC_SDA_SET_IN; //SDA����Ϊ����

    for (i = 0; i < 8; i++)
    {
        IIC_SCL_LOW;
        iic_delay_us(1);	//2
        IIC_SCL_HING;
        receive <<= 1;

        if (IIC_SDA_READ)
            receive++;

        iic_delay_us(1);	//2
    }

    if (!ack)
        iic_nack(); //����nACK
    else
        iic_ack(); //����ACK

    return receive;
}
