/*****************************************************************************************************
 **** @CompanyName  : Wuxi Zhongyi Smart Technology Co., Ltd.
 **** @FlieName     : sts_token.c
 **** @Description  : sts_token
 **** @Author       : YangAiXiang
 **** @Contact      : 18651577416
 **** @UpdateRecord : -
 **** ------20201105: 1、创建文件；
******************************************************************************************************/

#include "main.h"

/*数据结构体*/
sts_token_t sts_token_data;
sts_soe_t sts_soe_data;

/*加密密码本*/
const uint8_t uc_real_SUBTAB1[16] = { 14, 10, 7, 9, 12, 3, 2, 5, 13, 0, 15, 1, 4, 8, 6, 11};
const uint8_t uc_real_SUBTAB2[16] = { 12, 8, 2, 13, 7, 6, 1, 3, 11, 5, 9, 15, 0, 4, 10, 14};
const uint8_t uc_real_PERTAB [64] = { 55, 42, 10, 18, 24, 21, 44, 35,
                                      2, 22, 56, 43, 27, 58,  9, 50,
                                      6, 36, 12, 61, 37, 38, 53, 16,
                                      62,  3,  7,  4, 32, 20, 63, 25,
                                      51, 52, 54, 33, 49, 19, 46, 29,
                                      48, 31, 23, 30, 41, 28, 13,  5,
                                      40, 60, 39, 11, 15, 17,  1,  0,
                                      57, 34, 59,  8, 47, 14, 45, 26
                                    };
/* 中仪解密密码本 */
const unsigned char uc_real_SUBTAB1D[16] = { 1, 7, 6, 8, 11, 15, 14, 3, 5, 4, 13, 9, 12, 2, 0, 10};
const unsigned char uc_real_SUBTAB2D[16] = { 11, 9, 5, 1, 13, 10, 6, 15, 8, 2, 4, 0, 12, 14, 7, 3};
const unsigned char uc_real_PERTABD [64] = { 62, 49, 17, 25, 34, 18, 61, 58, 3, 50, 11, 32, 39, 33, 41, 30, 19, 14, 38, 59, 24, 12, 47, 5, 15, 13, 53, 55, 28, 16, 51, 31, 8, 21, 48, 43, 42, 52, 36, 9, 44, 37, 40, 22, 7, 56, 2, 29, 26, 46, 1, 4, 27, 0, 6, 10, 23, 60, 54, 63, 35, 20, 57, 45};

/* STS 官方软件解密本 */
//const unsigned char uc_real_SUBTAB1D[16] = { 12, 6, 2, 7, 13, 9, 5, 4, 1, 10, 14, 8, 0, 3, 15, 11};
//const unsigned char uc_real_SUBTAB2D[16] = { 9, 11, 6, 5, 12, 7, 14, 2, 13, 3, 1, 15, 4, 8, 0, 10};
//const unsigned char uc_real_PERTABD [64] ={ 55, 54, 8, 25, 27, 47, 16, 26, 59, 14, 2, 51, 18, 46, 61, 52, 23, 53, 3, 37, 29, 5, 9, 42, 4, 31, 63, 12, 45, 39, 43, 41, 28, 35, 57, 7, 17, 20, 21, 50, 48, 44, 1, 11, 6, 62, 38, 60, 40, 36, 15, 32, 33, 22, 34, 0, 10, 56, 13, 58, 49, 19, 24, 30};


/**********************************************************************
**函数原型:	void sts_ns_delay (void)
**函数作用:	KCT超时处理函数
**入口参数:	无
**出口参数:	无
**备    注: 用于Token Type类型切换时的超时判断
************************************************************************/
uint16_t kct_timecnt;
uint16_t kct_change_flag;
static uint8_t kct1_done = 0, kct2_done = 0, kct3_done = 0, kct4_done = 0;
static uint8_t dtc1_kt = 0, dtc2_kt = 0;
void sts_ns_delay (void)
{
    if(kct_change_flag)
    {
        if(++kct_timecnt > STS_save_data.kct_timeout)
        {
            kct_timecnt = 0;
            kct_change_flag = 0;

            dtc1_kt = 0;
            dtc2_kt = 0;
            kct1_done = 0;
            kct2_done = 0;
            STS_log_print("Token KCT Timeout !PROCESS_");
        }
    }
}
/**********************************************************************
**函数原型:	void sts_token_init(void)
**函数作用:	KCT超时定时器初始化
**入口参数:	无
**出口参数:	无
**备    注: 用于Token Type类型切换时的超时判断
************************************************************************/
static mtimer_handle_t mtimer_handle_sts_ns_delay;
void sts_token_init(void)
{
    g_mtimer_info.creat(&mtimer_handle_sts_ns_delay, sts_ns_delay, 1000, 1000);
}

/*****************************************************************************************************
 **** @brief   : sts_soe_tid 处理函数
******************************************************************************************************/
/**********************************************************************
**函数原型:	void sts_write_index_read(TID_TYPE_T type)
**函数作用:	读取TID查找索引
**入口参数:	TID_TYPE_T type	TID的类型
**出口参数:	uint8_t* 对应TID类型的地址
**备    注:
************************************************************************/
uint8_t* sts_write_index_read(Token_Process_TYPE_T type)
{
    // 数据地址
    uint8_t* tid_data = NULL;
    // Flash读取的类型
    flash_DataLayer_operation_t OP;

    // 根据不同的类型执行操作
    if (type == PROCESS_CREDIT)
    {
        tid_data = (uint8_t*)&Meter_STS_tid_Info.TID_credit;
        OP = FLASH_OP_STS_TID_CREDIT_INDEX;
    }
    else if (type == PROCESS_CURRENCY)
    {
        tid_data = (uint8_t*)&Meter_STS_tid_Info.TID_currency;
        OP = FLASH_OP_STS_TID_CUREENCY_INDEX;
    }
    else if (type == PROCESS_CLEAN)
    {
        tid_data = (uint8_t*)&Meter_STS_tid_Info.TID_clean;
        OP = FLASH_OP_STS_TID_CLEAN_INDEX;
    }

    // 从Flash中读取数据
    if (tid_data != NULL)
    {
        Flash_storage_process(Operation_Read, OP, tid_data);
    }

    return tid_data;
}
/**********************************************************************
**函数原型:	void sts_write_index_write(TID_TYPE_T type)
**函数作用:	写入TID查找索引
**入口参数:	TID_TYPE_T type	TID的类型
**出口参数:	无
**备    注:
************************************************************************/
void sts_write_index_write(Token_Process_TYPE_T type)
{
	// 数据地址
	uint8_t* tid_data = NULL;
	// Flash读取的类型
	flash_DataLayer_operation_t OP;

	// 根据不同的类型执行操作
	if (type == PROCESS_CREDIT)
	{
		tid_data = (uint8_t*)&Meter_STS_tid_Info.TID_credit;
		OP = FLASH_OP_STS_TID_CREDIT_INDEX;
	}
	else if (type == PROCESS_CURRENCY)
	{
		tid_data = (uint8_t*)&Meter_STS_tid_Info.TID_currency;
		OP = FLASH_OP_STS_TID_CUREENCY_INDEX;
	}
	else if (type == PROCESS_CLEAN)
	{
		tid_data = (uint8_t*)&Meter_STS_tid_Info.TID_clean;
		OP = FLASH_OP_STS_TID_CLEAN_INDEX;
	}

	// 从Flash中存储数据
	if (tid_data != NULL)
	{
		Flash_storage_process(Operation_Write, OP, tid_data);
	}
	else
	{
		STS_log_print("TID pointer err");
	}

}
/**********************************************************************
**函数原型:	void sts_soe_his_tid_read(TID_TYPE_T type, uint8_t* receive_data)
**函数作用:	读取TID数据
**入口参数:	TID_TYPE_T type	TID的类型
			uint8_t* receive_data 存储数据地址
**出口参数:	无
**备    注:
************************************************************************/
void sts_soe_his_tid_read(Token_Process_TYPE_T type, uint8_t* receive_data)
{
    // Flash读取的类型
    flash_DataLayer_operation_t OP;

    // 根据不同的类型执行操作
    if (type == PROCESS_CREDIT)
    {
        OP = FLASH_OP_STS_TID_CREDIT_DATA;
    }
    else if (type == PROCESS_CURRENCY)
    {
        OP = FLASH_OP_STS_TID_CUREENCY_DATA;
    }
    else if (type == PROCESS_CLEAN)
    {
        OP = FLASH_OP_STS_TID_CLEAN_DATA;
    }

    // 读取数据
    Flash_storage_process(Operation_Read, OP, receive_data);
}
/**********************************************************************
**函数原型:	void sts_soe_tid_write(TID_TYPE_T type, int tid_data)
**函数作用:	单条TID的数据存储
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
// 单条tid数据存储
void sts_soe_tid_write(Token_Process_TYPE_T type, int tid_data)
{
    // 数据存储的地址
    uint32_t addr;
    // 数据存储的大小
    uint8_t datasize = FLASH_STS_TID_DATA_BUFFER_SIZE;

    // 根据不同的类型执行操作
    if (type == PROCESS_CREDIT)
    {
        addr = FLASH_STS_TID_CREDIT_DATA_ADDR + Meter_STS_tid_Info.TID_credit.write_index * datasize;
    }
    else if (type == PROCESS_CURRENCY)
    {
        addr = FLASH_STS_TID_CURRENCY_DATA_ADDR + Meter_STS_tid_Info.TID_currency.write_index * datasize;
    }
    else if (type == PROCESS_CLEAN)
    {
        addr = FLASH_STS_TID_CLEAN_DATA_ADDR + Meter_STS_tid_Info.TID_clean.write_index * datasize;
    }

    // 数据存储到flash
    flash_Write((uint8_t*)&tid_data, addr, datasize);
}
/**********************************************************************
**函数原型:	void sts_his_tid_buffer_clear(void)
**函数作用:	历史tid数据清除
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
// 历史tid数据清除
void sts_his_tid_buffer_clean(void)
{
    // TID索引清除
    memset((uint8_t*)&Meter_STS_tid_Info, 0, sizeof(Meter_STS_tid_Info));
    flash_Write((uint8_t*)&Meter_STS_tid_Info, FLASH_STS_TID_CREDIT_INDEX_ADDR, sizeof(Meter_STS_tid_Info));

    // TID历史数据清除
    int zero[256] = {0};
    flash_Write((uint8_t*)&zero, FLASH_STS_TID_CREDIT_DATA_ADDR, FLASH_STS_TID_DATA_SIZE);
    flash_Write((uint8_t*)&zero, FLASH_STS_TID_CURRENCY_DATA_ADDR, FLASH_STS_TID_DATA_SIZE);
    flash_Write((uint8_t*)&zero, FLASH_STS_TID_CLEAN_DATA_ADDR, FLASH_STS_TID_DATA_SIZE);
	
	
	
}
/**********************************************************************
**函数原型:	void sts_token_save_soe_data(int tid)
**函数作用:	TID历史数据排序
**入口参数:	无
**出口参数:	无
**备    注: 主要用于查找最小TID 作为判断Old的基准
************************************************************************/
void sts_tid_sort(uint8_t* data, uint8_t len, uint8_t dir)
{
    // 基础校验（无法校验对齐和字节序）
    if (data == NULL)
    {
        STS_log_print("sort data err!");
        return ;
    }

    // 强转uint8_t*为int*
	int *int_arr = (int*)data;

    // 冒泡排序（原地排序，直接修改uint8_t数组内容）
    for (size_t i = 0; i < len - 1; i++)
    {
        uint8_t swapped = 0;

        for (size_t j = 0; j < len - 1 - i; j++)
        {
            if (int_arr[j] > int_arr[j + 1])
            {
                int temp = int_arr[j];
                int_arr[j] = int_arr[j + 1];
                int_arr[j + 1] = temp;
                swapped = 1;
            }
        }

        if (!swapped) break;
    }	
}



/**********************************************************************
**函数原型:	void sts_token_save_soe_data(int tid)
**函数作用:	TID数据的存储和索引的更新
**入口参数:	无
**出口参数:	无
**备    注:
************************************************************************/
//存token 条数和 tid记录
void sts_token_save_soe_data(Token_Process_TYPE_T type, int tid)
{
    // TID查找索引的指针
    sts_soe_t *index;
    // 保存TID历史数据
    sts_soe_tid_write(type, tid);
    WDT_Clear();

    // 根据不同的类型执行操作
    if (type == PROCESS_CREDIT)
    {
        index = &Meter_STS_tid_Info.TID_credit;
    }
    else if (type == PROCESS_CURRENCY)
    {
        index = &Meter_STS_tid_Info.TID_currency;
    }
    else if (type == PROCESS_CLEAN)
    {
        index = &Meter_STS_tid_Info.TID_clean;
    }

    // 增加index 长度, 并判断是否写满
    if(++index->write_index >= SAVE_TID_MAX_CNT)
    {
        index->write_index = 0;
        index->write_max_flag = 1;
    }


    // 更新TID查找索引写入到flash
    sts_write_index_write(type);
}


/*****************************************************************************************************
 **** @defgroup: uint8_t* decrypt_token(uint8_t* key, uint8_t* token_data)
 **** @brief   : sts_token	解密
 **** @param    uint8_t* key		meter_key(HEX)
 **** @param    char* token_data		token(HEX)
 **** @return   uint8_t*		解密后的数据
******************************************************************************************************/
uint8_t* decrypt_token(uint8_t* key, uint8_t* token_data)
{
    static uint8_t permuted_data[8];
    static uint8_t new_key[8];
    static uint8_t new_data[8];
    int i;

    memcpy(new_key, key, 8);
    memcpy(new_data, token_data, 8);

    // clear all arrays
    for(i = 0; i < 8; i++)
        permuted_data[i] = 0;

    for(i = 0; i < 16; i++)
    {
        // permutation - see IEC62055-41 7.3.3.2
        memcpy(permuted_data, permutation(new_data, DECRYPT), 8);

        // substitution - see IEC62055-41 7.3.3.3
        memcpy(new_data, substitution(permuted_data, new_key, DECRYPT), 8);

        // key rotation - see IEC62055-41 7.3.3.4
        memcpy(new_key, key_rotation_right(new_key), 8);
    }

    return new_data;
}
//---------------------------------------------------------------------------
// key rotation right - rotate the key 12 bits right. Takes the key
// and returns the rotated key
//---------------------------------------------------------------------------

uint8_t * rotate_key_right(uint8_t* key)
{
    static uint8_t rotated_meter_key[8];

    rotated_meter_key[7] = (key[6] >> 4) + (key[5] << 4);
    rotated_meter_key[6] = (key[5] >> 4) + (key[4] << 4);
    rotated_meter_key[5] = (key[4] >> 4) + (key[3] << 4);
    rotated_meter_key[4] = (key[3] >> 4) + (key[2] << 4);
    rotated_meter_key[3] = (key[2] >> 4) + (key[1] << 4);
    rotated_meter_key[2] = (key[1] >> 4) + (key[0] << 4);
    rotated_meter_key[1] = (key[0] >> 4) + (key[7] << 4);
    rotated_meter_key[0] = (key[7] >> 4) + (key[6] << 4);

    return rotated_meter_key;
}

//---------------------------------------------------------------------------
// substitution pocess - see IEC62055-41 6.5.4.2
//---------------------------------------------------------------------------
uint8_t * substitution(uint8_t* raw_data, uint8_t * key, uint8_t action)
{
    static uint8_t substituted_data[8];
    uint8_t data_nibbles[16];
    uint8_t key_nibbles[16];
    int i;
    uint8_t comp;

    if(action == ENCRYPT)
        comp = 0x08;      // check forth bit
    else
        comp = 0x01;      // check first bit

    // split the bytes into nibbles
    for(i = 0; i < 8; i++) // do all 8 bytes
    {
        substituted_data[i] = 0;      // clear arrays
        data_nibbles[2 * i] = raw_data[i] >> 4;
        data_nibbles[(2 * i) +1] = raw_data[i] & 0x0f;
        key_nibbles[2 * i] = key[i] >> 4;
        key_nibbles[(2 * i) +1] = key[i] & 0x0f;
    }

    for(i = 0; i < 16; i++) // do all 16 nibbles
    {
        if(key_nibbles[i] & comp)    // if 1st (4th for encryption) bit of nibble = 1
        {
            if(action == ENCRYPT)
                data_nibbles[i] = uc_real_SUBTAB2[data_nibbles[i]];
            else
                data_nibbles[i] = uc_real_SUBTAB2D[data_nibbles[i]];
        }
        else
        {
            if(action == ENCRYPT)
                data_nibbles[i] = uc_real_SUBTAB1[data_nibbles[i]];
            else
                data_nibbles[i] = uc_real_SUBTAB1D[data_nibbles[i]];
        }
    }

    // now re-constitute the hex bytes from the nibbles
    for(i = 0; i < 8; i++)
    {
        substituted_data[i] = data_nibbles[2 * i] << 4 | (data_nibbles[2 * i + 1] & 0x0f);
    }

    return substituted_data;
}

//---------------------------------------------------------------------------
// permutation process - see IEC62055-41 6.5.4.3
//---------------------------------------------------------------------------
uint8_t * permutation(uint8_t* raw_data, uint8_t action)
{
    static uint8_t permuted_data[8];
    uint8_t p_table_val, bit_val, byte_count, bit_pos;
    uint8_t i;

    for(i = 0; i < 8; i++)
        permuted_data[i] = 0x0;

    for(bit_pos = 0; bit_pos < 64; bit_pos++) // do all 64 bits
    {
        byte_count = bit_pos / 8;  // check for integral byte boundary

        if(action == ENCRYPT)
            p_table_val = uc_real_PERTAB[bit_pos];
        else
            p_table_val = uc_real_PERTABD[bit_pos];

        // get the bit value from the source data at 'bit_pos'
        bit_val = raw_data[7 - byte_count]; // temp storage

        if(bit_val & (1 << bit_pos % 8))
            bit_val = 0x01;
        else
            bit_val = 0;

        // now set the bit value in the permuted data at bit position 'p_table_val'
        permuted_data[7 - (p_table_val / 8)] |= bit_val << (p_table_val % 8);
    }

    return permuted_data;
}

//---------------------------------------------------------------------------
// key rotation right process - see IEC62055-41 7.3.3.4
//---------------------------------------------------------------------------
uint8_t * key_rotation_right(uint8_t* meter_key)
{
    static uint8_t rotated_key_right[8];

    rotated_key_right[0] = meter_key[0] >> 1 | meter_key[7] << 7;
    rotated_key_right[1] = meter_key[1] >> 1 | meter_key[0] << 7;
    rotated_key_right[2] = meter_key[2] >> 1 | meter_key[1] << 7;
    rotated_key_right[3] = meter_key[3] >> 1 | meter_key[2] << 7;
    rotated_key_right[4] = meter_key[4] >> 1 | meter_key[3] << 7;
    rotated_key_right[5] = meter_key[5] >> 1 | meter_key[4] << 7;
    rotated_key_right[6] = meter_key[6] >> 1 | meter_key[5] << 7;
    rotated_key_right[7] = meter_key[7] >> 1 | meter_key[6] << 7;

    return rotated_key_right;
}

/*****************************************************************************************************
 **** @defgroup: uint8_t check_ValidationResult (int tid)
 **** @brief   : 检查token有效性
 **** @param    int tid
 **** @return   0：失败   1：成功
******************************************************************************************************/
uint8_t check_ValidationResult(Token_Process_TYPE_T type, int tid)
{
	log_print(LL_ALL, "checkTID:%d", tid);
    // 用于临时存储从flash中读出的历史TID
    uint8_t tid_his_buf[1024];

    // TID索引的指针
    sts_soe_t* ptid = NULL;

    // 根据类型的不同,读取TID索引
    ptid = (sts_soe_t*)sts_write_index_read(type);

    // 读取失败
    if (ptid == NULL)
    {
        STS_log_print("TID Index read err!");
        return 0;
    }

    // 获取TID存储过的个数
    uint16_t index_num = ptid->write_index;

    if (ptid->write_max_flag)
    {
        index_num = SAVE_TID_MAX_CNT;
    }

    // 获取历史TID
    sts_soe_his_tid_read(type, tid_his_buf);

    // used 的判断
    // 遍历TID,查询是否使用过
    for (uint8_t i = 0; i < index_num; i ++)
    {
        if (tid == *( (int *)(tid_his_buf +  i * sizeof(int) ) ))
        {
            // token 使用过
            sts_token_data.ValidationResult = UsedError;

            //used
            STS_log_print("Token UsedError !");
            return 0;
        }
    }

    // old的判断分为两种
    // 1. 表内TID存满了,与表内存储的最小TID比较
    if (ptid->write_max_flag)
    {
        // 重新排序,把最小的tid放到首位
        sts_tid_sort(tid_his_buf, index_num, 0);
        log_print(LL_ALL, "MinTID:%d", *( (int *) (tid_his_buf ) ) );

        if( tid < * ( (int *) (tid_his_buf ) ) )
        {
            // token 过时
            sts_token_data.ValidationResult = OldError;
            log_print(LL_ALL, "Token OldError !\r\n");
            return 0;
        }
    }
    // 2. 表内TID没存满,与默认TID比较
    else
    {
        if (tid < STS_save_data.min_tid)
        {
            sts_token_data.ValidationResult = OldError;
            log_print(LL_ALL, "Token OldError !\r\n");
            return 0;
        }
    }

    // 不是过期、用过的token先临时保存在每个TID的结构体里
    // 用于存储历史TID
    ptid->Soe_TID = tid;

    return 1;
}


//计算token中的amount
#include <math.h>
uint32_t token_get_amount (uint8_t *token)
{
    //6.3.6 Amount: TransferAmount
    uint8_t tmp, i;
    uint32_t amount;
    tmp = (token[4] >> 6) & 0x03;	//查看最高两位是否为0，区分计算amount

    if(tmp)
    {
        amount = token[4] & 0x3f;	//去掉最高2位
        amount = amount << 8 | token[5];
        amount = pow(10, tmp) * amount;

        for(i = 1; i <= tmp; i++)
        {
            amount += 16384 * pow(10, i - 1);
        }
    }
    else
    {
        amount = token[4];
        amount = amount << 8 | token[5];
    }

    return amount;
}

//计算token中的货币充值--IEC 62055-41-2018  6.3.6.3
float token_get_currency (uint8_t *token)
{
    uint8_t i;
    uint64_t amount;
    float currency;
    uint8_t e, e0, e1, e2, e3, e4, s;

    e0 = (token[4] >> 6) & 0x01;
    e1 = (token[4] >> 7) & 0x01;
    e2 = ((token[0] & 0x0F) >> 0) & 0x01;
    e3 = ((token[0] & 0x0F) >> 1) & 0x01;
    e4 = ((token[0] & 0x0F) >> 2) & 0x01;

    e = 1 * e0 + 2 * e1 + 4 * e2 + 8 * e3 + 16 * e4;
    s = ((token[0] & 0x0F) >> 3) & 0x01;

    if(e)
    {
        amount = token[4] & 0x3f;	//去掉最高2位
        amount = amount << 8 | token[5];
        amount = pow(10, e) * amount;

        for(i = 1; i <= e; i++)
        {
            amount += 16384 * pow(10, i - 1);
        }
    }
    else
    {
        amount = token[4] & 0x3F;
        amount = amount << 8 | token[5];
    }

    currency = ((float)amount / 100000); //保留精度？

    if(s == 1)//符号位判断
        currency = -currency;

    return currency;
}

/*****************************************************************************************************
 **** @defgroup: uint8_t DecryptToken(char *token,char *token2,char *token3,char *token4,char *key)
 **** @brief   : sts_token	解密接口
**** @param    char *token		token，十进制字符串				eg:55363104363571328371
 **** @param    char *key		meterkey，十六进制字符串			eg:E653341F9D5BF36F
 **** @return   0：失败   1：成功
******************************************************************************************************/
uint8_t DecryptToken(char *token, char *key)
{
    uint32_t i;
    int amount = 0, tid = 0, random = 0, token_class = 0, subclass = 0;
    float currency;

    uint8_t token_type = KWH;
    Token_Process_TYPE_T TID_TYPE = PROCESS_NULL;
    uint8_t tr[3] = {0};

    uint8_t decrypted_token[8] = {0};
    uint8_t hex_token[10] = {0};
    uint8_t meter_key[8] = {0};
    uint8_t dec_token[8] = {0};
    char token_str[18] = {0};

    uint8_t control[8] = {0};
    static int kenho = 0, kenlo = 0, kt = 0, KRN = 0;
    int KEN = 0, ti = 0;

    static uint8_t NKLO[15] = {0};
    static uint8_t NKHO[15] = {0};
    static uint8_t NKMO1[15] = {0};
    static uint8_t NKMO2[15] = {0};
    static uint8_t SGCLO[15] = {0};
    static uint8_t SGCHO[15] = {0};

    int m_code;
    static int RO = 0, RES = 0;

    //判断token的长度
	uint8_t len = strlen(token);
    if(strlen(token) != 20)
    {
        STS_log_print("Token less than 20 digits! Please re-enter.PROCESS_");
        return 0;
    }

    //判断key的长度
    if(strlen(key) != 16)
    {
        STS_log_print("Meterkey less than 16 digits!");
        return 0;
    }


    //清空数据结构体
    memset((uint8_t *)&sts_token_data, 0, sizeof(sts_token_t));

    //将十进制字符串转换为十六进制字符串
    decimal_to_hex(token, token_str);

    //将字符串存进数组中(HEX)
    str_hex(token_str, hex_token);
    str_hex(key, meter_key);

    // extract the class bits from token1
    tr[0] = hex_token[0];
    tr[1] = (hex_token[5] >> 4 & 0x01);
    tr[2] = (hex_token[5] >> 3 & 0x01);

    // now transpose the class bits
    if(tr[0] & 0x01)     // 1st bit positive
        hex_token[5] |= 0x08;
    else
        hex_token[5] &= 0xf7;

    if(tr[0] & 0x02)     // 2nd bit positive
        hex_token[5] |= 0x10;
    else
        hex_token[5] &= 0xef;

    if(tr[1] & 0x01)     // 3rd bit positive
        hex_token[0] |= 0x02;
    else
        hex_token[0] &= 0xfd;

    if(tr[2] & 0x01)     // 4th bit positive
        hex_token[0] |= 0x01;
    else
        hex_token[0] &= 0xfe;

    token_class = hex_token[0] & 0x03;

    // remove the first two bits from the 66 bits for all tokens
    for(i = 0; i < 8; i++)
        hex_token[i] = hex_token[i + 1];

    memcpy(hex_token, hex_token, 8); // re-constitute the hex bytes (only 8 now)

    if(token_class != 1) //class1不需要解密
    {
        // EA07-STA
        memcpy(decrypted_token, decrypt_token(meter_key, hex_token), 8);
        STS_log_print("decrypted_token:%02X%02X%02X%02X%02X%02X%02X%02X\r\n", decrypted_token[0], decrypted_token[1], decrypted_token[2], decrypted_token[3]
                      , decrypted_token[4], decrypted_token[5], decrypted_token[6], decrypted_token[7]);

        subclass = (decrypted_token[0] >> 4);

        if(subclass > 3 && subclass < 8 && token_class == 0)	//货币，暂时不用
            token_type = CURRENCY;
        else
            token_type = KWH;

        if(token_class != 3)
        {
            //6.3.7 CRC: CyclicRedundancyCode
            if(token_type == KWH) // 余量、清除事件
            {
                if(sts_token_cal_crc(decrypted_token, token_class))
                    return 0;
            }
            else
            {
                // 金额 class 0
                if(sts_token_cal_crc_c(decrypted_token, token_class))
                    return 0;
            }
        }
    }

    //CLASS为0时，为充值功能，目前只做了subclass0-1-2-3，代表kWh,Water,Gas,Time,subclass4-5-6-7，代表货币类型
    if(token_class == 0)
    {
        subclass = (decrypted_token[0] >> 4);

        if(subclass > 3 && subclass < 8)	//货币
        {
            token_type = CURRENCY;
            TID_TYPE = PROCESS_CURRENCY;
        }
        else if(subclass >= 0 && subclass < 4) //用量
        {
            token_type = KWH;
            TID_TYPE = PROCESS_CREDIT;
        }
        else
        {
            sts_token_data.TokenResult = FunctionError;
            STS_log_print("Token FunctionError !PROCESS_");
            return 0;
        }

        random = decrypted_token[0] & 0x0f;

        tid = decrypted_token[1];
        tid = tid << 8 | decrypted_token[2];
        tid = tid << 8 | decrypted_token[3];

        //检查token有效性
        if(check_ValidationResult(TID_TYPE, tid) == 0)
            return 0;

        // 判断解析出来的货币类型和表内货币类型是否一致
        // 是否为余量类型货币
        if(token_type == KWH && Meter_STS_Info.charge_type == PROCESS_CREDIT)
        {
            //计算amount
            amount = token_get_amount(decrypted_token);

            if(amount + STS_credit_Info.current_credit * 10 > STS_save_data.MaxCredit)
            {
                sts_token_data.TokenResult = OverflowError;
                STS_log_print("Token OverflowError !PROCESS_");
                return 0;
            }

            if(subclass == 0)
                strcpy(sts_token_data.unit, "0.1kWh"); //电

            if(subclass == 1)
                strcpy(sts_token_data.unit, "0.1kL"); //水

            if(subclass == 2)
                strcpy(sts_token_data.unit, "0.1M3"); //气

            if(subclass == 3)
                strcpy(sts_token_data.unit, "0.1min"); //时间
        }
        // 是否为金额类型货币
        else if(token_type == CURRENCY && Meter_STS_Info.charge_type == PROCESS_CURRENCY)
        {
            //计算currency
            currency = token_get_currency(decrypted_token);

            //转换成金额，非用量，需要自行更改变量
            if(currency + STS_currency_Info.current_currency > STS_save_data.MaxCredit)
            {
                sts_token_data.TokenResult = OverflowError;
                STS_log_print("Token OverflowError !PROCESS_");
                return 0;
            }

            if(subclass == 4)
                strcpy(sts_token_data.unit, "Electricity Currency"); //电(金额)

            if(subclass == 5)
                strcpy(sts_token_data.unit, "Water Currency"); //水(金额)

            if(subclass == 6)
                strcpy(sts_token_data.unit, "Gas Currency"); //气(金额)

            if(subclass == 7)
                strcpy(sts_token_data.unit, "Time Currency"); //时间(金额)

        }
        else	//没做的功能认为是FunctionError
        {
            sts_token_data.TokenResult = FunctionError;
            STS_log_print("Meter prepaid mode type err!");
            return 0;
        }

        //DDTK无法用来充值 6.5.2.3.3 Page-47
        if(STS_save_data.KeyType == DDTK)
        {
            sts_token_data.ValidationResult = DDTKError;
            STS_log_print("Token DDTKError !PROCESS_");
            return 0;
        }

        //only for TCT-01 6.5.2.4 Page-49
        if(STS_save_data.KeyType == DCTK)
        {
            sts_token_data.ValidationResult = DDTKError;
            STS_log_print("Token KeyTypeError !PROCESS_");
            return 0;
        }

        if(token_type == KWH && Meter_STS_Info.charge_type == PROCESS_CREDIT)
        {
            sts_token_data.amount = amount;
        }
        else if (token_type == CURRENCY && Meter_STS_Info.charge_type == PROCESS_CURRENCY)
        {
            sts_token_data.currency = currency;
        }

        /********可根据实际需要在函数外部调用*******/

        // Token成功充值后标志置位
        METER_TOKEN_CREDIT_AMOUNT_WAIT_SAVE_FLAG = 1;
        sts_soe_data.Soe_TID = tid;
        return 1;
    }

    //CLASS为1时，为测试指令
    if(token_class == 1)
    {
        // check crc
        if(sts_token_cal_crc(hex_token, token_class))
            return 0;

        subclass = (hex_token[0] >> 4);

        control[0] = hex_token[0] & 0x0f;
        control[1] = hex_token[1];
        control[2] = hex_token[2];
        control[3] = hex_token[3];
        control[4] = hex_token[4];

        m_code = hex_token[5];

        if(STS_save_data.m_code != m_code)//test
        {
            sts_token_data.AuthenticationResult = MfrCodeError;
            STS_log_print("Token MfrCodeError!");
            return 0;
        }

        if(subclass == 0)
        {
            uint32_t datal = control[1] << 24 | control[2] << 16 | control[3] << 8 | control[4];
            uint8_t datah = control[0];

            if(datah == 0x0F && datal == 0xFFFFFFFF)
            {
                STS_log_print("1.LatchPROCESS_");
                STS_log_print("2.LCD Display FullPROCESS_");//屏幕全显
                STS_log_print("3.Display cumulative consumptionPROCESS_");//在屏幕中显示累计用电量或用水量
                STS_log_print("4.KRN:%dPROCESS_", STS_save_data.KRN);
                STS_log_print("5.TI:%dPROCESS_", STS_save_data.TariffRate);
                STS_log_print("7.Max Power Limit:%dPROCESS_", STS_save_data.MaximumPowerLimit);
                STS_log_print("10.Ver :%s PROCESS_", SOFTWARE_VERSION);
                STS_log_print("14.EA-07PROCESS_");
                STS_log_print("15.KCT:02PROCESS_");
                STS_log_print("16.SGC:%dPROCESS_", STS_save_data.SGC);
                STS_log_print("17.KEN:%dPROCESS_", STS_save_data.KEN);
                STS_log_print("18.DRN:%sPROCESS_", STS_save_data.DRN);
            }
            else if(datal & (0x01 << 0))
            {
                STS_log_print("1.LatchPROCESS_");
            }
            else if(datal & (0x01 << 1))
            {
                STS_log_print("2.LCD Display FullPROCESS_");
            }
            else if(datal & (0x01 << 2))//累计用电量
            {
                STS_log_print("3.Display cumulative consumptionPROCESS_");
            }
            else if(datal & (0x01 << 3))
            {
                STS_log_print("4.KRN:%dPROCESS_", STS_save_data.KRN);
            }
            else if(datal & (0x01 << 4))
            {
                STS_log_print("5.TI:%dPROCESS_", STS_save_data.TariffRate);
            }
            else if(datal & (0x01 << 5))
            {
                sts_token_data.TokenResult = FunctionError;
                STS_log_print("6.Token FunctionError !PROCESS_");
                return 0;
            }
            else if(datal & (0x01 << 6))
            {
                sts_token_data.TokenResult = FunctionError;
                STS_log_print("7.Max Power Limit:%dPROCESS_", STS_save_data.MaximumPowerLimit);
                return 0;
            }
            else if(datal & (0x01 << 7))
            {
                sts_token_data.TokenResult = FunctionError;
                STS_log_print("8.Token FunctionError !PROCESS_");
                return 0;
            }
            else if(datal & (0x01 << 8))
            {
                sts_token_data.TokenResult = FunctionError;
                STS_log_print("9.Token FunctionError !PROCESS_");
                return 0;
            }
            else if(datal & (0x01 << 9))
            {
                STS_log_print("10.Ver :%s PROCESS_", SOFTWARE_VERSION);
                return 0;
            }
            else if(datal & (0x01 << 10))
            {
                sts_token_data.TokenResult = FunctionError;
                STS_log_print("11.Token FunctionError !PROCESS_");
                return 0;
            }
            else if(datal & (0x01 << 11))
            {
                sts_token_data.TokenResult = FunctionError;
                STS_log_print("12.Token FunctionError !PROCESS_");
                return 0;
            }
            else if(datal & (0x01 << 12))
            {
                sts_token_data.TokenResult = FunctionError;
                STS_log_print("13.Token FunctionError !PROCESS_");
                return 0;
            }
            else if(datal & (0x01 << 13))
            {
                STS_log_print("14.EA-07PROCESS_");
                return 0;
            }
            else if(datal & (0x01 << 14))
            {
                STS_log_print("15.KCT:02PROCESS_");
                return 0;
            }
            else if(datal & (0x01 << 15))
            {
                STS_log_print("16.SGC:%dPROCESS_", STS_save_data.SGC);
                return 0;
            }
            else if(datal & (0x01 << 16))
            {
                STS_log_print("17.KEN:%dPROCESS_", STS_save_data.KEN);
                return 0;
            }
            else if(datal & (0x01 << 17))
            {
                STS_log_print("18.DRN:%sPROCESS_", STS_save_data.DRN);
                return 0;
            }
            else
            {
                sts_token_data.TokenResult = FunctionError;
                STS_log_print("Token FunctionError !PROCESS_");
                return 0;
            }
        }
        else
        {
            sts_token_data.TokenResult = FunctionError;
            STS_log_print("Token FunctionError !PROCESS_");
            return 0;
        }

        /*
        subclass = 0 为测试指令，其余subclass值预留
        根据control的值对应不同功能
        control = 0xfffffffff  0 = Test 0
        control = 0x01<<0      1 = Load Switch
        control = 0x01<<1      2 = Display
        control = 0x01<<2      3 = Cumulative Consumption
        control = 0x01<<3      4 = KRN/KT
        control = 0x01<<4      5 = TI
        control = 0x01<<5      6 = Token Reader
        control = 0x01<<6      7 = Max Power Limit
        control = 0x01<<7      8 = Tamper Status
        control = 0x01<<8      9 = Power Consumption
        control = 0x01<<9      10 = Software Version
        control = 0x01<<10     11 = Phase Power Imbalance
        control = 0x01<<11     12 = Water Meter Factor
        control = 0x01<<12     13 = Tariff Rate
        control = 0x01<<13     14 = Display EA Number
        control = 0x01<<14     15 = Display No of KCT Supported
        control = 0x01<<15     16 = Display SGC
        control = 0x01<<16     17 = Display KEN
        control = 0x01<<17     18 = Display DRN
        */
    }

    //CLASS为2时，为Meter-specific management
    if(token_class == 2)
    {
        subclass = (decrypted_token[0] >> 4);

        //only for TCT-01 6.5.2.4 Page-49
        if(STS_save_data.KeyType == DCTK)
        {
            sts_token_data.TokenResult = KeyTypeError;
            STS_log_print("Token KeyTypeError !PROCESS_");
            return 0;
        }



        //注：当subclass=3，subclass=4，subclass=8，subclass=9时，为修改SectionDecoderKey功能
        if(subclass == 3) //1stKCT
        {
            memcpy(dec_token, decrypted_token, 8);
            kt = dec_token[1] & 0x03; //子密钥

            if(dtc2_kt)
            {
                dtc2_kt = 0;

                //6.5.2.4 Tab26
                if((STS_save_data.KeyType != DITK && kt == DITK) || (STS_save_data.KeyType == DUTK && kt == DCTK))
                {
                    kct1_done = 0;
                    kct2_done = 0;
                    sts_token_data.TokenResult = KeyTypeError;
                    STS_log_print("Token KeyTypeError !PROCESS_");
                    return 0;
                }

                //only for TCT-01
                if((kt == DCTK && STS_save_data.KeyType <= DCTK) || (kt == DUTK && STS_save_data.KeyType == DCTK) || (kt == DDTK && STS_save_data.KeyType == DCTK))
                {
                    kct1_done = 0;
                    kct2_done = 0;
                    sts_token_data.TokenResult = KeyTypeError;
                    STS_log_print("Token KeyTypeError !PROCESS_");
                    return 0;
                }

                //6.5.2.3.3
                if(STS_save_data.KeyType == DDTK && kt == DCTK)
                {
                    kct1_done = 0;
                    kct2_done = 0;
                    sts_token_data.ValidationResult = DDTKError;
                    STS_log_print("Token DDTKError !PROCESS_");
                    return 0;
                }
            }

            kct1_done = 1;
            dtc1_kt = 1;

            kenho = dec_token[0] & 0x0f;   // key expiry high order bits
            KRN = dec_token[1] >> 4;       // key revision number

            if(dec_token[1] & 0x08)     // rollover bit set?
                RO = 1;
            else
                RO = 0;

            if(dec_token[1] & 0x04)     // res bit set?
                RES = 1;
            else
                RES = 0;

            NKHO[0] = dec_token[2];
            NKHO[1] = dec_token[3];
            NKHO[2] = dec_token[4];
            NKHO[3] = dec_token[5];
        }

        if(subclass == 4) //2ndKCT
        {
            //输入过kct1，再判断kt值
            if(dtc1_kt)
            {
                dtc1_kt = 0;

                if(kt == DCTK)
                {
                    kct1_done = 0;
                    kct2_done = 0;
                    sts_token_data.TokenResult = KeyTypeError;
                    STS_log_print("Token KeyTypeError !PROCESS_");
                    return 0;
                }

                //6.5.2.4 Tab26
                if((STS_save_data.KeyType != DITK && kt == DITK) || (STS_save_data.KeyType == DUTK && kt == DCTK))
                {
                    kct1_done = 0;
                    kct2_done = 0;
                    sts_token_data.TokenResult = KeyTypeError;
                    STS_log_print("Token KeyTypeError !PROCESS_");
                    return 0;
                }

                //only for TCT-01
                if((kt == DCTK && STS_save_data.KeyType <= DCTK ) || (kt == DUTK && STS_save_data.KeyType == DCTK ) || (kt == DDTK && STS_save_data.KeyType == DCTK))
                {
                    kct1_done = 0;
                    kct2_done = 0;
                    sts_token_data.TokenResult = KeyTypeError;
                    STS_log_print("Token KeyTypeError !PROCESS_");
                    return 0;
                }

                //6.5.2.3.3
                if(STS_save_data.KeyType == DDTK && kt == DCTK)
                {
                    kct1_done = 0;
                    kct2_done = 0;
                    sts_token_data.ValidationResult = DDTKError;
                    STS_log_print("Token DDTKError !PROCESS_");
                    return 0;
                }
            }

            memcpy(dec_token, decrypted_token, 8);

            kct2_done = 1;
            dtc2_kt = 1;

            ti = dec_token[1];   // tariff index
            kenlo = dec_token[0] & 0x0f;   // key expiry low order bits

            NKLO[0] = dec_token[2];
            NKLO[1] = dec_token[3];
            NKLO[2] = dec_token[4];
            NKLO[3] = dec_token[5];
        }

        if(subclass == 8) //KCT3
        {
            memcpy(dec_token, decrypted_token, 8);

            kct3_done = 1;

            // extract all the data
            if(RES == 0)
            {
                SGCLO[0] = dec_token[0] & 0x0f;
                SGCLO[1] = dec_token[1];
                NKMO2[0] = dec_token[2];
                NKMO2[1] = dec_token[3];
                NKMO2[2] = dec_token[4];
                NKMO2[3] = dec_token[5];
            }
            else          // triplet
            {
                SGCLO[0] = (dec_token[0] & 0x0f) << 4 | (dec_token[1]>>4);
                SGCLO[1] = (dec_token[1] & 0x0f) << 4 | (dec_token[2]>>4);
                SGCLO[2] = (dec_token[2] & 0x0f) << 4 | (dec_token[3]>>4);
            }

        }

        if(subclass == 9) //KCT4
        {
            memcpy(dec_token, decrypted_token, 8);

            kct4_done = 1;
            // extract all the data

            SGCHO[0] = dec_token[0] & 0x0f;
            SGCHO[1] = dec_token[1];
            NKMO1[0] = dec_token[2];
            NKMO1[1] = dec_token[3];
            NKMO1[2] = dec_token[4];
            NKMO1[3] = dec_token[5];
        }

        // 是一些常规功能，例如修改一些参数
        if(!(kct1_done || kct2_done || kct3_done || kct4_done))
        {
            random = decrypted_token[0] & 0x0f;
            tid = decrypted_token[1];
            tid = tid << 8 | decrypted_token[2];
            tid = tid << 8 | decrypted_token[3];

            //计算得到amount
            amount = token_get_amount(decrypted_token);
            uint16_t data = decrypted_token[4] << 8 | decrypted_token[5];

            //检查token有效性
            // 这里是算做 清除事件的TID验证
            if(check_ValidationResult(PROCESS_CLEAN, tid) == 0)
                return 0;

            //需要根据不同功能做出相应的处理
            if(subclass == 0)//MaximumPowerLimit
            {
                //STS_save_data.MaximumPowerLimit = amount;
				Meter_STS_Info.Tamper_Config.Tamper_Config_OverPower = amount;
				eeprom_stroage_process(Operation_Write, User_Prepay_Charge, (uint8_t*)&Meter_STS_Info, sizeof(Meter_STS_Info));
				
                // 这里目前还没做MaximumPowerLimit的存储,有需要可以添加
                STS_log_print("Set MaximumPower Limit:%dPROCESS_", amount);
            }
            //ClearCredit，清除余额吧
            else if (subclass == 1)
            {
                //6.3.13 Table 23
                if(data == 0)
                {
                    // 当前的剩余余量、累计充值余量、充值token数重置
                    memset(&STS_credit_Info, 0, sizeof(STS_credit_Info));
                    eeprom_stroage_process(Operation_Write, User_Prepay_Charge, (uint8_t*)&Meter_STS_Info, sizeof(Meter_STS_Info));
                    STS_log_print("Clear Electricity CreditPROCESS_");
                }
                else if(data == 4)
                {
                    // 当前的剩余金额、累计充值金额、充值token数重置
                    memset(&STS_currency_Info, 0, sizeof(STS_currency_Info));
                    eeprom_stroage_process(Operation_Write, User_Prepay_Charge, (uint8_t*)&Meter_STS_Info, sizeof(Meter_STS_Info));
                    STS_log_print("Clear Electricity Currency CreditPROCESS_");
                }
                else if(data == 0xFFFF)
                {
                    // 余量相关数据重置
                    memset(&STS_credit_Info, 0, sizeof(STS_credit_Info));

                    // 金额相关数据重置
                    memset(&STS_currency_Info, 0, sizeof(STS_currency_Info));
                    eeprom_stroage_process(Operation_Write, User_Prepay_Charge, (uint8_t*)&Meter_STS_Info, sizeof(Meter_STS_Info));
                    STS_log_print("Clear All CreditPROCESS_");
                }
                else
                {
                    sts_token_data.TokenResult = RangeError;
                    STS_log_print("Token RangeError! PROCESS_");
                    return 0;
                }
            }
            // 费率修改
            else if (subclass == 2)//TariffRate
            {
                if(data < 1 || data > 99)
                {
                    sts_token_data.TokenResult = RangeError;
                    STS_log_print("Token RangeError! PROCESS_");
                    return 0;
                }

                STS_save_data.TariffRate = data;
                // 这里目前还没做TariffRate的存储,有需要可以添加
                STS_log_print("TariffRate:%d", STS_save_data.TariffRate);
                return 0;
            }
            // 事件清除
            else if (subclass == 5)//ClearTamperCondition
            {
                METER_TOKEN_CLEAN_WAIT_PROCESS_FLAG = 1;
                STS_log_print("ClearTamper");
            }
            else if (subclass == 6)//MaxPhasePowerUnbal
            {
                sts_token_data.TokenResult = FunctionError;
                STS_log_print("Token FunctionError !PROCESS_");
                return 0;
            }
            else if (subclass == 7)//WaterMeterFactor
            {
                sts_token_data.TokenResult = FunctionError;
                STS_log_print("Token FunctionError !PROCESS_");
                return 0;
            }
            else if (subclass == 10)//Extended Token Set
            {
                //STS202-5
                uint8_t Index, FlagValue;
                uint16_t FlagIndex, ControlValue;
                Index = decrypted_token[4] >> 2;

                STS_log_print("Index    :%dPROCESS_", Index);

                if(Index == 63)
                {
                    FlagIndex = (((decrypted_token[4] & 0x03) << 8)|(decrypted_token[5]&0xFE))>>1;
                    FlagValue = decrypted_token[5] & 0x01;
                    STS_log_print("FlagIndex:%dPROCESS_", FlagIndex);
                    STS_log_print("FlagValue:%dPROCESS_", FlagValue);
                }
                else if(Index <= 62)
                {
                    ControlValue = ((decrypted_token[4] & 0x03) << 8) | decrypted_token[5];
                    STS_log_print("ControlValue:%dPROCESS_", ControlValue);
                }
                else
                {
                    sts_token_data.TokenResult = FormatError;
                    STS_log_print("Token FormatError! PROCESS_");
                    return 0;
                }

                STS_log_print("Extended Token SetPROCESS_");
            }
            else if (subclass == 11)//Reserved for Prop Use
            {
                sts_token_data.TokenResult = FunctionError;
                STS_log_print("Token FunctionError !PROCESS_");
                return 0;
            }
            else
            {
                sts_token_data.TokenResult = FunctionError;
                STS_log_print("Token FunctionError !PROCESS_");
                return 0;
            }

            //这里已经成功，存储token soe参数
            sts_token_save_soe_data(PROCESS_CLEAN, tid);
        }

        //当修改了KCT1或KCT2中的某一个参数时，应开始超时计数
        if((kct1_done + kct2_done) == 1)
        {
            kct_change_flag = 1;
            kct_timecnt = 0;

            if(kct1_done == 1)
            {
                sts_token_data.TokenResult = KCT1;
                STS_log_print("1stKCT PROCESS_");
                return 0;
            }

            if(kct2_done == 1)
            {
                sts_token_data.TokenResult = KCT2;
                STS_log_print("2ndKCT PROCESS_");
                return 0;
            }
        }

        if(kct1_done && kct2_done)    //是修改keychange token功能
        {
            uint8_t longflag = 0;
            uint32_t xfer_sgc = 0;
            char new_key[20] = {0};

            KEN = kenho << 4 | kenlo;
            memcpy(new_key, NKHO, 4);

            if(kct3_done && !kct4_done)
            {
                xfer_sgc = (uint32_t)(SGCLO[0] << 16) + (uint32_t)(SGCLO[1] << 8) + (uint32_t)(SGCLO[2]);
                STS_save_data.SGC = xfer_sgc;
            }

            if(kct3_done && kct4_done)
            {
                longflag = 1;
                memcpy(&new_key[4], NKMO2, 4);
                memcpy(&new_key[8], NKMO1, 4);
                xfer_sgc = (uint32_t)(SGCHO[0] << 20) + (uint32_t)(SGCHO[1] << 12) + (uint32_t)(SGCLO[0] << 8) + (uint32_t)(SGCLO[1]);
                STS_save_data.SGC = xfer_sgc;
            }

            if(longflag)//基本是EA11用到
            {
                memcpy(&new_key[12], NKLO, 4);
            }
            else
            {
                memcpy(&new_key[4], NKLO, 4);
                sprintf(STS_save_data.meter_key, "%02X%02X%02X%02X%02X%02X%02X%02X", new_key[0], new_key[1], new_key[2], new_key[3], new_key[4], new_key[5], new_key[6], new_key[7]);
            }

            // 清除内存中存储的TID值
            if(RO == 1)
            {
                // TID相关数据的清除
                sts_his_tid_buffer_clean();

                STS_log_print("Clear TID SOE !PROCESS_");
            }

            kct1_done = 0;
            kct2_done = 0;
            kct_change_flag = 0;
            kct_timecnt = 0;
            dtc1_kt = 0;
            dtc2_kt = 0;

            STS_save_data.KRN = KRN;
            STS_save_data.KEN = KEN;
            //修改成功后给父密钥值
            STS_save_data.KeyType = kt;
			eeprom_stroage_process(Operation_Write, User_Prepay_Charge, (uint8_t*)&Meter_STS_Info, sizeof(Meter_STS_Info));
            STS_log_print("Key Change Done !PROCESS_");
        }
    }

    //class = 3预留
    if(token_class == 3)// reserved token class - no crc!
    {
        subclass = (decrypted_token[0] >> 4);

        control[0] = decrypted_token[0] & 0x0f;
        control[1] = decrypted_token[1];
        control[2] = decrypted_token[2];
        control[3] = decrypted_token[3];
        control[4] = decrypted_token[4];
        control[5] = decrypted_token[5];
        control[6] = decrypted_token[6];
        control[7] = decrypted_token[7];

        sts_token_data.TokenResult = FunctionError;
        STS_log_print("Token FunctionError !PROCESS_");
        return 0;
    }

    return 1;
}

/*****************************************************************************************************
 **** @brief   : CRC16     check
******************************************************************************************************/
#define MODBUS_CRC_SEED_VALUE	(0xFFFF)
#define MODBUS_POLY_VALUE		(0xa001)
void token_calc_crc(uint8_t *data, uint32_t datalen, uint16_t *crc)
{
    uint16_t crc_val = MODBUS_CRC_SEED_VALUE;
    uint32_t i = 0;
    uint32_t j = 0;

    if ((NULL == data) || (0 == datalen))
    {
        return ;
    }

    for (i = datalen; i > 0; i--)
    {
        crc_val ^= *data;

        for (j = 0; j < 8; j++)
        {
            if (crc_val & 0x0001)
            {
                crc_val = (crc_val >> 1) ^ MODBUS_POLY_VALUE;
            }
            else
            {
                crc_val >>= 1;
            }
        }

        data++;
    }

    *crc = crc_val;
}

//校验token的crc
//1：失败   0：成功
uint8_t sts_token_cal_crc (uint8_t * data, uint8_t class)
{
    uint16_t crc;
    uint8_t crcbuff[7] = {0};

    if(class == 1)
        crcbuff[0] = 0x01;
    else if(class == 2)
        crcbuff[0] = 0x02;
    else if(class == 3)
        crcbuff[0] = 0x03;

    memcpy(&crcbuff[1], data, 6);
    token_calc_crc(crcbuff, 7, &crc);

    if(crc != (data[7] << 8 | data[6]))
    {
        sts_token_data.AuthenticationResult = CRCError;
        STS_log_print("Token CRCError ! PROCESS_");
        return 1;
    }

    return 0;
}

//校验token的crc   IEC 62055-41-2018  6.3.22
//1：失败   0：成功
uint8_t sts_token_cal_crc_c (uint8_t * data, uint8_t class)
{
    uint16_t crc;
    uint8_t crcbuff[8] = {0};

    if(class == 1)
        crcbuff[0] = 0x01;
    else if(class == 2)
        crcbuff[0] = 0x02;
    else if(class == 3)
        crcbuff[0] = 0x03;

    memcpy(&crcbuff[1], data, 6);
    crcbuff[7] = 0x01;
    token_calc_crc(crcbuff, 8, &crc);

    if(crc != (data[7] << 8 | data[6]))
    {
        sts_token_data.AuthenticationResult = CRCError;
        STS_log_print("Token CRCError ! PROCESS_");
        return 1;
    }

    return 0;
}

/*****************************************************************************************************
 **** @defgroup: void decimal_to_hex(const char* decimal_str, char* hex)
 **** @brief   : 字符转换
 **** @param    const char* decimal_str   十进制字符串				eg:55363104363571328371
 **** @param    char* hex                十六进制字符串			eg:E653341F9D5BF36F
 **** @return   NULL
******************************************************************************************************/
void decimal_to_hex(const char* decimal_str, char* hex)
{
    char hex_digits[] = "0123456789ABCDEF";
    int len = strlen(decimal_str);
    int remainder = 0;
    int hex_pos = 0;  // 初始值为 0
    char temp[100];  // 临时存储字符串

    // 处理特殊情况：输入为0
    if (strcmp(decimal_str, "0") == 0)
    {
        hex[0] = '0';
        hex[1] = '\0';
        return;
    }

    // 创建一个副本，避免直接修改输入字符串
    strcpy(temp, decimal_str);

    // 循环直到所有数字处理完毕
    while (strcmp(temp, "0") != 0)
    {
        remainder = 0;

        // 对每一位进行除法操作
        for (int i = 0; i < len; i++)
        {
            int current_digit = (temp[i] - '0') + remainder * 10;
            temp[i] = (current_digit / 16) + '0';
            remainder = current_digit % 16;
        }

        // 确保不会超出 hex 数组的边界
        if (hex_pos < 18)
        {
            hex[hex_pos++] = hex_digits[remainder];  // 将余数转换为十六进制字符
        }
        else
        {
            break;
        }

    }

    // 反转十六进制字符串
    for (int i = 0; i < hex_pos / 2; i++)
    {
        char tmp = hex[i];
        hex[i] = hex[hex_pos - i - 1];
        hex[hex_pos - i - 1] = tmp;
    }

    // 终止符，标记字符串的结束
    hex[hex_pos] = '\0';
}

/*****************************************************************************************************
 **** @defgroup: void decimal_to_hex(const char* decimal_str, char* hex)
 **** @brief   : 字符串转进数组里
 **** @param    char *str
 **** @param    uint8_t *hex
 **** @return   NULL
******************************************************************************************************/
void str_hex (char *str, uint8_t *hex)
{
    uint8_t i, hex_tmp;

    for (i = 0; i < strlen(str); i++)
    {
        hex_tmp = str[i];

        if (hex_tmp <= '9')
            hex_tmp -= '0';
        else
            hex_tmp = hex_tmp + 10 - 'A';

        if (i % 2)
        {
            hex[i >> 1] &= 0xF0;
            hex[i >> 1] |= (hex_tmp & 0x0F);
        }
        else
        {
            hex[i >> 1] &= 0x0F;
            hex[i >> 1] |= ((hex_tmp & 0x0F) << 4);

        }
    }
}

//#include "table.h"
void sts_update_meter_key (void)
{
    char meterbuf[18] = {0};

//	sprintf(meterbuf,"55%02X%02X%02X%02X%02X%02X%02X",g_table_info.addr[0], g_table_info.addr[1], g_table_info.addr[2], g_table_info.addr[3], g_table_info.addr[4], g_table_info.addr[5],g_table_info.addr[6]);
    strcpy(STS_save_data.meter_key, meterbuf);
}

#include "at.h"

static at_result_t at_KeyType_quare(void)
{
    at_server_printfln("+KT: %d", STS_save_data.KeyType);
    return AT_RESULT_OK;
}

static at_result_t KeyType_setup(const char *args)
{
    int i, type;
    char buf[32] = {0};
    //查询数据是否超出限制
    i = at_req_parse_args(args, "=%d", &type);

    if (i != 1 )
        return AT_RESULT_PARSE_FAILE;

    if(type > DCTK || type < DITK)
        return AT_RESULT_PARSE_FAILE;

    STS_save_data.KeyType = type;
//    STS_save_data_write();

    at_KeyType_quare();

    return AT_RESULT_OK;
}

AT_CMD_EXPORT("AT+KT", "=<KeyType>", NULL, at_KeyType_quare, KeyType_setup, NULL)

