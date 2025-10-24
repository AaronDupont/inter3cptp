/*****************************************************************************************************
****公司名称：■无锡淘金智能科技有限公司
****文件名称：■eeprom.c
****摘    要：■EEPROM驱动程序
****作	  者：■杨爱祥
****联系方式：■18651577416
****更新记录：
******************************************************************************************************/
#include "eeprom.h"

/*****************************************************************************************************
函数名称：	uint8_t eeprom_init(void)
函数功能：	对EEPROM的仿真IIC的端口进行初始化
输入参数：	无
返回参数：	返回0:初始化失败
--------	返回1:初始化成功
******************************************************************************************************/
uint8_t eeprom_init(void)
{

    myiic_init();

    if (eeprom_check())
    {
//		log_print(LL_ALL, "DataLayer storage init success !!!\r\n");
        for(uint8_t i = 0; i < (uint8_t)DATALAYER_OPERATION_MAX; i++)
        {
            DataLayer_operation(MAINDATA_READ, (DataLayer_operation_t)i);
        }

        epprom_err = 0;
        product_process(3, 1004, 1); //检测状态变更
        return 1;
    }
    else
    {
        epprom_err = 1;
//		log_print(LL_ALL, "DataLayer storage init err!!!\r\n");
        product_process(3, 1004, 0); //检测状态变更
        return 0;
    }
}

/*****************************************************************************************************
函数名称：	uint8_t eeprom_read_byte(uint32_t addr)
函数功能：	在EEPROM指定地址读出一个数据
输入参数：	uint32_t addr	开始读数的地址
返回参数：	读到的数据
******************************************************************************************************/
uint8_t eeprom_read_byte(uint32_t addr)
{
    uint8_t temp = 0;

    iic_start();

    if (EEPROM_TYPE > AT24C16)
    {
        //temp= (uint8_t)(addr >> 15) & 0X02
        temp = (uint8_t)(addr >> 13) & 0X08;
        iic_send_byte(EEPROM_CMD_WRITE | temp); //发送写命令
        iic_wait_ack();
        iic_send_byte((uint8_t)(addr >> 8)); //发送高地址
    }
    else
    {
        temp = (uint8_t)(addr >> 7) & 0X0E;
        iic_send_byte(EEPROM_CMD_WRITE | temp); //发送器件地址EEPROM_CMD_WRITE,写数据
    }

    iic_wait_ack();
    iic_send_byte((uint8_t)addr); //发送低地址
    iic_wait_ack();
    iic_start();
    iic_send_byte(EEPROM_CMD_READ | temp); //进入接收模式
    iic_wait_ack();
    temp = iic_read_byte(0);
    iic_stop(); //产生一个停止条件
    return temp;
}

/*****************************************************************************************************
函数名称：	void eeprom_write_byte(uint32_t addr, uint8_t data)
函数功能：	在EEPROM指定地址写入一个数据
输入参数：	uint32_t addr  	写入数据的目的地址
--------	uint8_t  data	要写入的数据
返回参数：	无
******************************************************************************************************/
void eeprom_write_byte(uint32_t addr, uint8_t data)
{
    iic_start();

    if (EEPROM_TYPE > AT24C16)
    {
        //iic_send_byte((EEPROM_CMD_WRITE | ((uint8_t)(addr >> 15) & 0X02))); //发送写命令
        iic_send_byte((EEPROM_CMD_WRITE | ((uint8_t)(addr >> 13) & 0X08))); //发送写命令
        iic_wait_ack();
        iic_send_byte((uint8_t)(addr >> 8)); //发送高地址
    }
    else
    {
        iic_send_byte(EEPROM_CMD_WRITE | ((uint8_t)(addr >> 7) & 0X0E)); //发送器件地址EEPROM_CMD_WRITE,写数据
    }

    iic_wait_ack();
    iic_send_byte((uint8_t)addr); //发送低地址
    iic_wait_ack();
    iic_send_byte(data); //发送字节
    iic_wait_ack();
    iic_stop();   //产生一个停止条件
    iic_delay_ms(10); //延时
}

/*****************************************************************************************************
函数名称：	void eeprom_read(uint32_t addr, uint8_t *pbuffer, uint32_t num)
函数功能：	在EEPROM里面的指定地址开始读出指定个数的数据
输入参数：	uint32_t addr   	开始读出的地址
--------	uint8_t *pbuffer		数据数组首地址
--------	uint32_t  num       要读出数据的个数
返回参数：	无
******************************************************************************************************/
void eeprom_read(uint32_t addr, uint8_t *pbuffer, uint32_t num)
{

    while (num--)
    {
        WDT_Clear(); // 看门狗

        *pbuffer++ = eeprom_read_byte(addr++);
    }
}


/*****************************************************************************************************
函数名称：	void eeprom_big_read(uint32_t addr, uint8_t *pbuffer, uint32_t num)
函数功能：	在EEPROM里面的指定地址开始读出指定个数的数据
输入参数：	uint32_t addr   	开始读出的地址
--------	uint8_t *pbuffer		数据数组首地址
--------	uint32_t  num       要读出数据的个数
返回参数：	无
******************************************************************************************************/
void eeprom_big_read(uint32_t addr, uint8_t *pbuffer, uint32_t num)
{
    uint16_t start_num = 0;
    uint16_t mid_page = 0;
    uint16_t last_num = 0;

    start_num = EEPROM_PAGE_NUM - addr % EEPROM_PAGE_NUM;

    if (num > start_num)
    {
        mid_page = (num - start_num) / EEPROM_PAGE_NUM;
        last_num = (num - start_num) % EEPROM_PAGE_NUM;

        //写第一页，start_num个
        eeprom_page_read(addr, pbuffer, start_num);
        addr += start_num;
        pbuffer += start_num;

        //写n页，EEPROM_PAGE_NUM个
        while (mid_page--)
        {
            WDT_Clear();
            eeprom_page_read(addr, pbuffer, EEPROM_PAGE_NUM);
            addr += EEPROM_PAGE_NUM;
            pbuffer += EEPROM_PAGE_NUM;
        };

        //写尾页，last_num个
        if (last_num)
            eeprom_page_read(addr, pbuffer, last_num);
    }
    else
    {
        //在第一页即可写下
        eeprom_page_read(addr, pbuffer, num);
    }
}

/*****************************************************************************************************
函数名称：	void eeprom_page_read(uint32_t addr, uint8_t *pbuffer, uint32_t num)
函数功能：	在EEPROM里面的指定地址开始写入指定个数的数据(一页内)
输入参数：	uint32_t addr   	开始写的地址
--------	uint8_t *pbuffer		数据数组首地址
--------	uint32_t   num		要写数据的个数,数值要小于EEPROM_PAGE_NUM
返回参数：	无
******************************************************************************************************/
void eeprom_page_read(uint32_t addr, uint8_t *pbuffer, uint32_t num)
{
    uint8_t temp = 0;

    iic_start();

    if (EEPROM_TYPE > AT24C16)
    {
        //temp= (uint8_t)(addr >> 15) & 0X02
        temp = (uint8_t)(addr >> 13) & 0X08;
        iic_send_byte(EEPROM_CMD_WRITE | temp); //发送写命令
        iic_wait_ack();
        iic_send_byte((uint8_t)(addr >> 8)); //发送高地址
    }
    else
    {
        temp = (uint8_t)(addr >> 7) & 0X0E;
        iic_send_byte(EEPROM_CMD_WRITE | temp); //发送器件地址EEPROM_CMD_WRITE,写数据
    }

    iic_wait_ack();
    iic_send_byte((uint8_t)addr); //发送低地址
    iic_wait_ack();
    iic_start();
    iic_send_byte(EEPROM_CMD_READ | temp); //进入接收模式
    iic_wait_ack();

    while (num)
    {
        if (num == 1)
            *pbuffer = iic_read_byte(0);
        else
            *pbuffer++ = iic_read_byte(1);

        num--;
    }

    iic_stop(); //产生一个停止条件
}
/*****************************************************************************************************
函数名称：	void eeprom_page_write(uint32_t addr, uint8_t *pbuffer, uint32_t num)
函数功能：	在EEPROM里面的指定地址开始写入指定个数的数据(一页内)
输入参数：	uint32_t addr   	开始写的地址
--------	uint8_t *pbuffer		数据数组首地址
--------	uint32_t   num		要写数据的个数,数值要小于EEPROM_PAGE_NUM
返回参数：	无
******************************************************************************************************/
void eeprom_page_write(uint32_t addr, uint8_t *pbuffer, uint32_t num)
{
    iic_start();

    if (EEPROM_TYPE > AT24C16)
    {
        //iic_send_byte((EEPROM_CMD_WRITE | ((uint8_t)(addr >> 15) & 0X02))); //发送写命令
        iic_send_byte((EEPROM_CMD_WRITE | ((uint8_t)(addr >> 13) & 0X08))); //发送写命令
        iic_wait_ack();
        iic_send_byte((uint8_t)(addr >> 8)); //发送高地址
    }
    else
    {
        iic_send_byte(EEPROM_CMD_WRITE | ((uint8_t)(addr >> 7) & 0X0E)); //发送器件地址EEPROM_CMD_WRITE,写数据
    }

    iic_wait_ack();
    iic_send_byte((uint8_t)addr); //发送低地址
    iic_wait_ack();

    while (num--)
    {
        iic_send_byte(*pbuffer++); //发送字节
        iic_wait_ack();
    }

    iic_stop();   //产生一个停止条件
    iic_delay_ms(10); //延时
}

/*****************************************************************************************************
函数名称：	void eeprom_write(uint32_t addr, uint8_t *pbuffer, uint32_t num)
函数功能：	在EEPROM里面的指定地址开始写入指定个数的数据
输入参数：	uint32_t addr   	开始写的地址
--------	uint8_t *pbuffer		数据数组首地址
--------	uint32_t   num		要写数据的个数
返回参数：	无
******************************************************************************************************/
void eeprom_write(uint32_t addr, uint8_t *pbuffer, uint32_t num)
{
    uint16_t start_num = 0;
    uint16_t mid_page = 0;
    uint16_t last_num = 0;

    start_num = EEPROM_PAGE_NUM - addr % EEPROM_PAGE_NUM;

    if (num > start_num)
    {
        mid_page = (num - start_num) / EEPROM_PAGE_NUM;
        last_num = (num - start_num) % EEPROM_PAGE_NUM;

        //写第一页，start_num个
        eeprom_page_write(addr, pbuffer, start_num);
        addr += start_num;
        pbuffer += start_num;

        //写n页，EEPROM_PAGE_NUM个
        while (mid_page--)
        {
            WDT_Clear();
            eeprom_page_write(addr, pbuffer, EEPROM_PAGE_NUM);
            addr += EEPROM_PAGE_NUM;
            pbuffer += EEPROM_PAGE_NUM;
        };

        //写尾页，last_num个
        if (last_num)
            eeprom_page_write(addr, pbuffer, last_num);
    }
    else
    {
        //在第一页即可写下
        eeprom_page_write(addr, pbuffer, num);
    }
}


/*****************************************************************************************************
函数名称：	uint8_t eeprom_check(void)
函数功能：	检查EEPROM是否正常
--------	这里用了查EEPROM是的最后一个地址(EEPROM_TYPE)来存储标志字，不清空数据
输入参数：	无
返回参数：	返回0:检测失败
--------	返回1:检测成功
******************************************************************************************************/
uint8_t eeprom_check(void)
{
    uint32_t temp = 0x00;
    uint32_t keybyte = EEPROM_RESET;
    uint8_t buf[EEPROM_PAGE_NUM];
    uint32_t i;

//用于EEPROM初始化    取消注释会将EE全部清空	 胡森改
//	keybyte = 0x00;
//	eeprom_write(EEPROM_TYPE-3,(uint8_t *)&keybyte,4);
//	keybyte = EEPROM_RESET;
////
    eeprom_read(EEPROM_TYPE - 3, (uint8_t *)&temp, 4); //避免每次开机都写EEPROM

    if (temp == EEPROM_RESET)
        return 1;
    else //排除第一次初始化的情况
    {
        eeprom_read(EEPROM_TYPE - 3, (uint8_t *)&temp, 4);

        if(temp == EEPROM_RESET)
            return 1;

        eeprom_read(EEPROM_TYPE - 3, (uint8_t *)&temp, 4);

        if(temp == EEPROM_RESET)
            return 1;

//		//清空全部缓存
//
//		eeprom_write(EEPROM_TYPE-3,(uint8_t *)&keybyte,4);

        eeprom_read(EEPROM_TYPE - 3, (uint8_t *)&temp, 4);

        if (temp != EEPROM_RESET)
        {
            for (i = 0; i < EEPROM_PAGE_NUM; i++)
			{
				buf[i] = 0x00;
			}
                

            for (i = 0; i < EEPROM_TYPE; i += EEPROM_PAGE_NUM)
            {
                WDT_Clear();//看门狗
                eeprom_write(i, buf, EEPROM_PAGE_NUM);
            }

            eeprom_write(EEPROM_TYPE - 3, (uint8_t *)&keybyte, 4);
			
			// 参数初始化标志设置为0x77
			MainData.power_up_para_init_flag = 0x77;
			DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_power_up_para_init_flag);
			DataLayer_operation(MAINDATA_READ, DATALAYER_OPERATION_power_up_para_init_flag);

		// 零线校正初始值
		MainData.em_value.D_Phase_parameter.Id_err = -0.46;
		DataLayer_operation(MAINDATA_WRITE , DATALAYER_OPERATION_CURRENT_D_ERR);
		
		// 校准系数初始值（默认1.0，不做校准）
		em_config.voltage_coefficient = 1.0;
		em_config.current_coefficient = 1.0;
		em_config.power_coefficient = 1.0;
		DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_VOLTAGE_COEF);
		DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_CURRENT_COEF);
		DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_POWER_COEF);
					
		if(MainData.power_up_para_init_flag != 0x77) //写入失败则再写入一次
			{
				MainData.power_up_para_init_flag = 0x77;//写入一个标记值
				DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_power_up_para_init_flag);
			}
			return 0;
		}
        else
        {
            return 0;
        }
    }
}

/*****************************************************************************************************
函数名称：	uint8_t eeprom_text(void)
函数功能：	检查EEPROM批量读写测试
输入参数：	无
返回参数：	返回0:检测失败
--------	返回1:检测成功
******************************************************************************************************/
uint8_t eeprom_text(void)
{
    uint8_t buf[100];
    uint32_t keybyte = EEPROM_RESET;
    uint8_t i;

    for (i = 0; i < 100; i++)
        buf[i] = keybyte;

    eeprom_write(0, buf, 100);

    for (i = 0; i < 100; i++)
        buf[i] = 0x00;

    eeprom_read(0, buf, 100);

    for (i = 0; i < 100; i++)
    {
        if (buf[i] != keybyte)
            return 0;
    }

    return 1;
}
