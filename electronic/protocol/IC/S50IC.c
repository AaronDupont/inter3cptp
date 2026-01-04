/*****************************************************************************************************
 **** @CompanyName  : Wuxi Zhongyi Smart Technology Co., Ltd.
 **** @FlieName     : alarm_process.c
 **** @Description  : 运行需要的参数代码
 **** @Author       : YangAiXiang
 **** @Contact      : 18651577416
 **** @UpdateRecord : -
 **** ------20210309: 1、创建运行环境文件；
******************************************************************************************************/
#include <main.h>





/*****************************************************************************************************
 **** @brief   : 硬件UART(更换接口修改此处)
******************************************************************************************************/

#define s50ic_uart_output(data)             own_uart0_output(data)
/*****************************************************************************************************
 **** @brief   : 变量定义
******************************************************************************************************/



// IC卡模块涉及到的数据
S50IC_data_t g_s50ic_data =
{
//    .ic_serial = 0x69469245,
//    .password = {0xff, 0xff, 0xff, 0xff, 0xff, 0xff},
    .frame_end_time = 10,		//100ms
    .recv_cnt = 0,
    .recv_down_flag = 0,
    .recv_timeout_startflag = 0,
    .recv_timeout_cnt = 0,
    .lock_flag = 0,
};


/*****************************************************************************************************
 **** @defgroup: void s50ic_gpio_init()
 **** @brief   : IC卡电源引脚初始化
 **** @param    void
 **** @return
******************************************************************************************************/
static void s50ic_power_gpio_init(void)
{
    GPIO_InitType GPIO_InitStruct;
    GPIO_InitStruct.GPIO_Pin = S50IC_PIN;
    GPIO_InitStruct.GPIO_Mode = GPIO_MODE_OUTPUT_CMOS;
    GPIOBToF_Init( S50IC_GPIO, &GPIO_InitStruct);

    S50IC_CTL(0);
}

/*****************************************************************************************************
 **** @defgroup: void S50IC_Init(void)
 **** @brief   : 模块初始化
******************************************************************************************************/
void S50IC_Init(void)
{
    s50ic_power_gpio_init(); // IC开电源引脚初始化

    memset(g_s50ic_data.recv_buff, 0, S50IC_RECV_BUF_LEN);
    memset(g_s50ic_data.send_buff, 0, S50IC_SEND_BUF_LEN);

    uart_ic_tx_wp = 0;
    uart_ic_tx_rp = 0;
}

/*****************************************************************************************************
 **** @brief   : 接收单字节函数重新定义
******************************************************************************************************/
void s50ic_recv_byte(uint8_t ch)
{
    //接收到数据，超时时间清零
    s50ic_start_timeout();
    //存储数据
    g_s50ic_data.recv_buff[g_s50ic_data.recv_cnt++] = ch;

    if (g_s50ic_data.recv_cnt >= S50IC_RECV_BUF_LEN)
    {
        g_s50ic_data.recv_cnt = 0;
    }
}

/*****************************************************************************************************
 **** @defgroup: void s50ic_start_timeout (void)
 **** @brief   : modbus接收数据延时检测
 **** @param    {*}
 **** @return   {*}
******************************************************************************************************/
void s50ic_start_timeout(void)
{
    g_s50ic_data.recv_timeout_startflag = 1;
    g_s50ic_data.recv_timeout_cnt = 0;
}

/*****************************************************************************************************
 **** @defgroup: void s50ic_check_recv_down (void)
 **** @brief   : 判断一帧数据接收完成，在10ms定时器中断中执行
 **** @param    {*}
 **** @return   {*}
******************************************************************************************************/
void s50ic_check_recv_down(void)
{
    if (g_s50ic_data.recv_timeout_startflag)   //开始进行接收超时判断
    {
        g_s50ic_data.recv_timeout_cnt++;

        if (g_s50ic_data.recv_timeout_cnt >=
                g_s50ic_data.frame_end_time)   //在指定时间内没收到任何数据，认为本帧数据结束
        {
            g_s50ic_data.recv_timeout_cnt = 0;
            g_s50ic_data.recv_timeout_startflag = 0;
            g_s50ic_data.recv_down_flag = 1;//接收完成标志
        }
    }
}


/*****************************************************************************************************
 **** @defgroup: uint32_t check_sum()
 **** @brief   : 异或校验
 **** @param    *buf: 地址  len：长度
 **** @return   校验和
******************************************************************************************************/
uint8_t xor_check_sum(const uint8_t *buf, uint16_t len)
{
    uint8_t check_sum = 0;

    for (int i = 0; i < len; i++)
    {
        check_sum ^= buf[i];
    }

    return ~check_sum;
}



/*****************************************************************************************************
 **** @defgroup: void card_read_block(uint8_t block_id, uint8_t *password)
 **** @brief   : 读卡-以块为单位
 **** @param    uint8_t block_id: 块区
                uint8_t *password：校验卡密码
 **** @return   void
******************************************************************************************************/
S50IC_ERR_CODE_t card_read_block(uint8_t block_id, uint8_t *password)
{
    uint8_t status = 0, i = 0;

    if (!g_s50ic_data.lock_flag)
    {
        return S50IC_IC_SERIAL_ERR;
    }

    memset(&g_s50ic_data.send_buff[0], 0, S50IC_SEND_BUF_LEN);

    g_s50ic_data.send_buff[i++] = 0x20;
    g_s50ic_data.send_buff[i++] = 0x00;       //地址默认为00
    g_s50ic_data.send_buff[i++] = S50IC_READ_BLOCK;     //表示读块指令
    g_s50ic_data.send_buff[i++] = 0x08;     // 读块指令中携带的有效数据8个字节
    g_s50ic_data.send_buff[i++] = 0x00;    //表示采用密码A校验卡片密码

    for (int j = 0; j < 6; j++)
    {
        g_s50ic_data.send_buff[i++] = password[j];
    }

    g_s50ic_data.send_buff[i++] = block_id;    //需要读取卡片的第num块数据
    g_s50ic_data.send_buff[i++] = xor_check_sum(&g_s50ic_data.send_buff[1], 11);
    g_s50ic_data.send_buff[i++] = 0x03;

    uart_ic_sendBuf(&g_s50ic_data.send_buff[0],

                    i);

    return S50IC_ERR_OK;
}

/*****************************************************************************************************
 **** @defgroup: void card_read_sector(uint8_t sector_id, uint8_t *password)
 **** @brief   : 读卡-以扇为单位
 **** @param    uint8_t block_id: 块区
                uint8_t *password：校验卡密码
 **** @return   void
******************************************************************************************************/
S50IC_ERR_CODE_t card_read_sector(uint8_t sector_id, uint8_t *password)
{
    uint8_t status = 0, i = 0;

    if (!g_s50ic_data.lock_flag)
    {
        return S50IC_IC_SERIAL_ERR;
    }

    memset(&g_s50ic_data.send_buff[0], 0, S50IC_SEND_BUF_LEN);

    g_s50ic_data.send_buff[i++] = 0x20;
    g_s50ic_data.send_buff[i++] = 0x00;       //地址默认为00
    g_s50ic_data.send_buff[i++] = S50IC_READ_SECTOR;     //表示读块指令
    g_s50ic_data.send_buff[i++] = 0x08;     // 读块指令中携带的有效数据8个字节
    g_s50ic_data.send_buff[i++] = 0x00;    //表示采用密码A校验卡片密码

    for (int j = 0; j < 6; j++)
    {
        g_s50ic_data.send_buff[i++] = password[j];
    }

    g_s50ic_data.send_buff[i++] = sector_id;    //需要读取卡片的第num块数据
    g_s50ic_data.send_buff[i++] = xor_check_sum(&g_s50ic_data.send_buff[1], 11);
    g_s50ic_data.send_buff[i++] = 0x03;
    uart_ic_sendBuf(&g_s50ic_data.send_buff[0], i);

    return S50IC_ERR_OK;
}

/*****************************************************************************************************
 **** @defgroup: void card_write_block(uint8_t block_id, uint8_t *password, uint8_t *write_data)
 **** @brief   : 写卡-以块为单位
 **** @param    uint8_t block_id: 块区
                uint8_t *password：校验卡密码
                uint8_t *write_data：待写入块区数据
 **** @return   void
******************************************************************************************************/
S50IC_ERR_CODE_t card_write_block(uint8_t block_id, uint8_t *password, uint8_t *write_data)
{
    uint8_t status = 0, i = 0;

    if (!g_s50ic_data.lock_flag)
    {
        return S50IC_IC_SERIAL_ERR;
    }

    if ((block_id % 4) == 3)
    {
        return S50IC_WRITE_ERR;
    }

    memset(&g_s50ic_data.send_buff[0], 0, S50IC_SEND_BUF_LEN);
    g_s50ic_data.send_buff[i++] = 0x20;
    g_s50ic_data.send_buff[i++] = 0x00;       //地址默认为00
    g_s50ic_data.send_buff[i++] = S50IC_WRITE_BLOCK;     //表示写块指令
    g_s50ic_data.send_buff[i++] = 0x18;     // 写块指令中携带的有效数据24个字节
    g_s50ic_data.send_buff[i++] = 0x00;    //表示采用密码A校验卡片密码

    for (int j = 0; j < 6; j++)
    {
        g_s50ic_data.send_buff[i++] = password[j];
    }

    g_s50ic_data.send_buff[i++] = block_id;    //需要读取卡片的第num块数据

    for (int j = 0; j < 16; j++)
    {
        g_s50ic_data.send_buff[i++] = write_data[j];
    }

    g_s50ic_data.send_buff[i++] = xor_check_sum(&g_s50ic_data.send_buff[1], 27);
    g_s50ic_data.send_buff[i++] = 0x03;
    uart_ic_sendBuf(&g_s50ic_data.send_buff[0], i);
    return S50IC_ERR_OK;
}

/*****************************************************************************************************
 **** @defgroup: vvoid card_write_sector(uint8_t sector_id, uint8_t *password, uint8_t *write_data)
 **** @brief   : 写卡-以扇为单位
 **** @param    uint8_t block_id: 块区
                uint8_t *password：校验卡密码
                uint8_t *write_data：待写入块区数据
 **** @return   void
******************************************************************************************************/
S50IC_ERR_CODE_t card_write_sector(uint8_t sector_id, uint8_t *password, uint8_t *write_data)
{
    uint8_t status = 0, i = 0;

    if (!g_s50ic_data.lock_flag)
    {
        return S50IC_IC_SERIAL_ERR;
    }

    memset(&g_s50ic_data.send_buff[0], 0, S50IC_SEND_BUF_LEN);
    g_s50ic_data.send_buff[i++] = 0x20;
    g_s50ic_data.send_buff[i++] = 0x00;       //地址默认为00
    g_s50ic_data.send_buff[i++] = S50IC_WRITE_SECTOR;     //表示读块指令
    g_s50ic_data.send_buff[i++] = 0x38;     // 写块指令中携带的有效数据56个字节
    g_s50ic_data.send_buff[i++] = 0x00;    //表示采用密码A校验卡片密码

    for (int j = 0; j < 6; j++)
    {
        g_s50ic_data.send_buff[i++] = password[j];
    }

    g_s50ic_data.send_buff[i++] = sector_id;    //需要读取卡片的第num块数据

    for (int j = 0; j < 48; j++)
    {
        g_s50ic_data.send_buff[i++] = write_data[j];
    }

    g_s50ic_data.send_buff[i++] = xor_check_sum(&g_s50ic_data.send_buff[1], 59);
    g_s50ic_data.send_buff[i++] = 0x03;
    uart_ic_sendBuf(&g_s50ic_data.send_buff[0], i);
    return S50IC_ERR_OK;
}

/*****************************************************************************************************
 **** @defgroup: void card_modify_sector_password(uint8_t sector_id, uint8_t *password)
 **** @brief   : 修改扇区密码
 **** @param    uint8_t sector_id: 扇区
                uint8_t *password：待修改密码
 **** @return   void
******************************************************************************************************/
S50IC_ERR_CODE_t card_modify_sector_password(uint8_t sector_id, uint8_t *old_password, uint8_t *new_password)
{
    uint8_t status = 0, i = 0;

    if (!g_s50ic_data.lock_flag)
    {
        return S50IC_IC_SERIAL_ERR;
    }

    memset(&g_s50ic_data.send_buff[0], 0, S50IC_SEND_BUF_LEN);
    g_s50ic_data.send_buff[i++] = 0x20;
    g_s50ic_data.send_buff[i++] = 0x00;       //地址默认为00
    g_s50ic_data.send_buff[i++] = S50IC_MODIFY_PASSWORD;     //修改扇区密码
    g_s50ic_data.send_buff[i++] = 0x0E;     // 读块指令中携带的有效数据15个字节
    g_s50ic_data.send_buff[i++] = 0x00;    //表示采用密码A校验卡片密码

    for (int j = 0; j < 6; j++)
    {
        g_s50ic_data.send_buff[i++] = old_password[j];
    }

    for (int j = 0; j < 6; j++)
    {
        g_s50ic_data.send_buff[i++] = new_password[j];
    }

    g_s50ic_data.send_buff[i++] = sector_id;    //需要读取卡片的第num块数据
    g_s50ic_data.send_buff[i++] = xor_check_sum(&g_s50ic_data.send_buff[1], 16);
    g_s50ic_data.send_buff[i++] = 0x03;
    uart_ic_sendBuf(&g_s50ic_data.send_buff[0], i);
    memcpy(&IC_Config.password[0], new_password, 6);


//    eeprom_global_data_2_e2(DATALAYER_OPERATION_ICPASSWD);

    return S50IC_ERR_OK;
}


/*****************************************************************************************************
 **** @defgroup: S50IC_ERR_CODE_t analysis_s50ic_return_status(uint8_t *buf)
 **** @brief   : 解析模块返回操作状态
 **** @param    uint8_t *buf： 返回数据
 **** @return   S50IC_ERR_CODE_t 转态
******************************************************************************************************/
S50IC_ERR_CODE_t analysis_s50ic_return_status(uint8_t *buf)
{
    uint8_t cmd = buf[2];
    uint8_t status = buf[4];
    S50IC_ERR_CODE_t ret;

    switch (cmd)
    {
        case S50IC_READ_BLOCK:
        case S50IC_READ_SECTOR:
            switch (status)
            {
                case 1:
                    ret = S50IC_PASSWORD_ERR;
                    break;

                case 2:
                    g_s50ic_data.lock_flag = 0;
                    ret = S50IC_NO_CARD_ERR;
                    break;

                case 4:
                    ret = S50IC_READ_ERR;
                    break;

                default:
                    ret = S50IC_ERR;
                    break;
            }

            break;

        case S50IC_WRITE_BLOCK:
        case S50IC_WRITE_SECTOR:
        case S50IC_MODIFY_PASSWORD:
            switch (status)
            {
                case 0:
                    ret = S50IC_ERR_OK;
                    break;

                case 1:
                    ret = S50IC_PASSWORD_ERR;
                    break;

                case 2:

                    g_s50ic_data.lock_flag = 0;
                    ret = S50IC_NO_CARD_ERR;
                    break;

                case 4:
                    ret = S50IC_WRITE_ERR;
                    break;

                default:
                    ret = S50IC_ERR;
                    break;
            }

            break;

        default:
            ret = S50IC_ERR;
            break;
    }

    return ret;
}

/*****************************************************************************************************
 **** @defgroup: uint32_t swap_uint32(uint32_t num)
 **** @brief   : 大小端转换
******************************************************************************************************/
uint32_t swap_uint32(uint32_t num)
{
    return ((num >> 24) & 0xff) | // 取出最高字节并移到最低位
           ((num >> 8) & 0xff00) | // 取出次高字节并移到次低位
           ((num << 8) & 0xff0000) | // 取出次低位并移到次高位
           ((num << 24) & 0xff000000); // 取出最低位并移到最高位
}

//仅供测试使用
void test_ic_send(uint8_t num)
{
    uint8_t buf[48];
    memset(&buf[0], 0, 48);

    switch (num)
    {
        case 3:
        case 6:
            card_read_block(0x02, &IC_Config.password[0]); //读取第2号块区数据
            break;

        case 4:
        case 8:
            card_read_sector(0x02, &IC_Config.password[0]);//读取第2号扇区数据
            break;

        case 5:
            for (int i = 0; i < 16; i++)
            {
                g_s50ic_data.send_buff[i] = i;
            }

            card_write_block(0x02, &IC_Config.password[0], &buf[0]);
            break;

        case 7:
            for (int i = 0; i < 48; i++)
            {
                g_s50ic_data.send_buff[i] = i;
            }

            card_write_sector(0x02, &IC_Config.password[0], &buf[0]);
            break;

        default :
            card_read_block(0x02, &IC_Config.password[0]); //读取第2号块区数据
            break;
    }
};


/*****************************************************************************************************
 **** @defgroup: void S50IC_recv_check(void)
 **** @brief   : 处理接收数据
******************************************************************************************************/
S50IC_ERR_CODE_t S50IC_recv_check(void)
{
    S50IC_ERR_CODE_t ret;

    if (g_s50ic_data.recv_down_flag == 0)  // 没有接受到数据都是退出状态
    {
        return 0;
    }

    g_s50ic_data.recv_down_flag = 0; // 进来直接取消接收标记
    uint16_t tmp_recv_cnt = g_s50ic_data.recv_cnt;
    g_s50ic_data.recv_cnt = 0;
    uint8_t *buf = &g_s50ic_data.recv_buff[0];

    // 打印接收数据
    IC_log_printf("recv_cnt :%d", tmp_recv_cnt);

    for(int i = 0 ; i < tmp_recv_cnt ; i++)
    {
        IC_log_printf("%02x ", g_s50ic_data.recv_buff[i]);
    }

    IC_log_printf("");

    if (buf[0] != 0x20 || buf[tmp_recv_cnt - 1] != 0x03)
    {
        //非完整帧
        memset(g_s50ic_data.recv_buff, 0, S50IC_RECV_BUF_LEN);

        return S50IC_FRAME_FORMAT_ERR;
    }
    else
    {
        //处理模块读取ic卡的数据
        if (buf[tmp_recv_cnt - 2] != xor_check_sum(&buf[1], tmp_recv_cnt - 3))
        {
            //帧校验失败
            log_print(LL_ALL, "cal bcc = %02x ", xor_check_sum(&buf[1], tmp_recv_cnt - 3) );
            memset(g_s50ic_data.recv_buff, 0, S50IC_RECV_BUF_LEN);
            return S50IC_FRAME_XOR_ERR;
        }

        if (tmp_recv_cnt == 14 && buf[2] == 0)
        {
            //第一次检查到IC卡
            uint32_t read_ic_serial = 0;
            memset(&read_ic_serial, 0, 4);
            memcpy(&read_ic_serial, &buf[8], 4);
            read_ic_serial = swap_uint32(read_ic_serial);



//            if (read_ic_serial == g_s50ic_data.ic_serial) {
//
            g_s50ic_data.lock_flag = 1;
            log_print(LL_ALL, "+ICID:get serial id %08X", read_ic_serial );
//						log_print(LL_ALL , "serial id right", read_ic_serial , g_s50ic_data.ic_serial);
            card_read_sector(0x08, &IC_Config.password[0]); // 读取第一个块中的token信息, 充值信用
            ret = S50IC_ERR_OK;

//            } else {
//                g_s50ic_data.lock_flag = 0;
//								log_print(LL_ALL , "+ICID:get serial id %08X ,e2 is %08x", read_ic_serial , g_s50ic_data.ic_serial);
//								ret = S50IC_IC_SERIAL_ERR;
//            }

        }
        else if (tmp_recv_cnt == 7)
        {
            //检查模块返回状态
            ret = analysis_s50ic_return_status(buf);

        }
        else if (buf[4] == 0)     //读取成功
        {
            uint8_t cmd = buf[2];

            switch (cmd)
            {
                case S50IC_READ_BLOCK:
                    memset(&g_s50ic_data.data[0], 0, 48);
                    memcpy(&g_s50ic_data.data[0], &buf[5], 16);

                    //  拿10个字节.拼接成hex字符串
                    array_to_hexstr(&g_s50ic_data.data[0], 10, (char *)sts_token);
                    scan_token.enter = 1;
                    gui_write_ee_flash_Event |= FLAG_WRITE_EE_IC_READ_EVENT;

                    ret = S50IC_ERR_OK;
                    break;

                case S50IC_READ_SECTOR:
                    memset(&g_s50ic_data.data[0], 0, 48);
                    memcpy(&g_s50ic_data.data[0], &buf[5], 48);




                    // 过滤前面的12个无关字节,   拿10个字节.拼接成hex字符串
                    array_to_hexstr(&(g_s50ic_data.data[12]), 10, (char *)sts_token);

                    // 打印接收到的token
                    IC_log_printf("token:");

                    for(int i = 0 ; i < 20 ; i++)
                    {
                        IC_log_printf("%c",	sts_token[i]);
                    }

                    scan_token.enter = 1;
                    gui_write_ee_flash_Event |= FLAG_WRITE_EE_IC_READ_EVENT;

                    ret = S50IC_ERR_OK;
                    break;

                default:
                    ret = S50IC_ERR_OK;
                    break;
            }
        }
        else
        {
            ret = S50IC_ERR;
        }
    }

    memset(g_s50ic_data.recv_buff, 0, S50IC_RECV_BUF_LEN);

    return ret;
}

/*****************************************************************************************************
 **** @defgroup: void S50IC_perform(void)
 **** @brief   : S50IC卡执行
******************************************************************************************************/
void S50IC_perform(void)
{
    S50IC_ERR_CODE_t ret;
    ret = S50IC_recv_check();

    switch(ret)
    {
        case S50IC_ERR_OK:
//            log_print(LL_ALL, "ok");
            break;

        case S50IC_FRAME_FORMAT_ERR:
            log_print(LL_ALL, "frame format err");
            break;

        case S50IC_FRAME_XOR_ERR:
            log_print(LL_ALL, "frame xor err");
            break;

        case S50IC_PASSWORD_ERR:
            log_print(LL_ALL, "passwd err");
            break;

        case S50IC_NO_CARD_ERR:
            log_print(LL_ALL, "no card err");
            break;

        case S50IC_READ_ERR:
            log_print(LL_ALL, "read err");
            break;

        case S50IC_WRITE_ERR:
            log_print(LL_ALL, "write err");
            break;

        case S50IC_IC_SERIAL_ERR:
            log_print(LL_ALL, "ic serial err");
            break;

        case S50IC_ERR:
            log_print(LL_ALL, "s50ic err");
            break;


    }
}


//#include "at.h"
//#include <ctype.h>


