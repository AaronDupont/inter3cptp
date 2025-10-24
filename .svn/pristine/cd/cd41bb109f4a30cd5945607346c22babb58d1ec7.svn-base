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


uint16_t kct_timecnt;
uint16_t kct_change_flag;
static uint8_t kct1_done = 0, kct2_done = 0, kct3_done = 0, kct4_done = 0;




/*加密密码本*/
const unsigned char uc_real_SUBTAB1[16] = { 14, 10, 7, 9, 12, 3, 2, 5, 13, 0, 15, 1, 4, 8, 6, 11};
const unsigned char uc_real_SUBTAB2[16] = { 12, 8, 2, 13, 7, 6, 1, 3, 11, 5, 9, 15, 0, 4, 10, 14};
const unsigned char uc_real_PERTAB [64] = { 55, 42, 10, 18, 24, 21, 44, 35,
                                            2, 22, 56, 43, 27, 58,  9, 50,
                                            6, 36, 12, 61, 37, 38, 53, 16,
                                            62,  3,  7,  4, 32, 20, 63, 25,
                                            51, 52, 54, 33, 49, 19, 46, 29,
                                            48, 31, 23, 30, 41, 28, 13,  5,
                                            40, 60, 39, 11, 15, 17,  1,  0,
                                            57, 34, 59,  8, 47, 14, 45, 26
                                          };
/*解密密码本*/
// 公司平台测试解码本
const unsigned char uc_real_SUBTAB1D[16] = { 1, 7, 6, 8, 11, 15, 14, 3, 5, 4, 13, 9, 12, 2, 0, 10};
const unsigned char uc_real_SUBTAB2D[16] = { 11, 9, 5, 1, 13, 10, 6, 15, 8, 2, 4, 0, 12, 14, 7, 3};
const unsigned char uc_real_PERTABD [64] = { 62, 49, 17, 25, 34, 18, 61, 58, 3, 50, 11, 32, 39, 33, 41, 30, 19, 14, 38, 59, 24, 12, 47, 5, 15, 13, 53, 55, 28, 16, 51, 31, 8, 21, 48, 43, 42, 52, 36, 9, 44, 37, 40, 22, 7, 56, 2, 29, 26, 46, 1, 4, 27, 0, 6, 10, 23, 60, 54, 63, 35, 20, 57, 45};

/*
深圳乐善平台的解码本
const unsigned char uc_real_SUBTAB1D[16] = { 12, 6, 2, 7, 13, 9, 5, 4, 1, 10, 14, 8, 0, 3, 15, 11};
const unsigned char uc_real_SUBTAB2D[16] = { 9, 11, 6, 5, 12, 7, 14, 2, 13, 3, 1, 15, 4, 8, 0, 10};
const unsigned char uc_real_PERTABD [64] ={ 55, 54, 8, 25, 27, 47, 16, 26, 59, 14, 2, 51, 18, 46, 61, 52, 23, 53, 3, 37, 29, 5, 9, 42, 4, 31, 63, 12, 45, 39, 43, 41, 28, 35, 57, 7, 17, 20, 21, 50, 48, 44, 1, 11, 6, 62, 38, 60, 40, 36, 15, 32, 33, 22, 34, 0, 10, 56, 13, 58, 49, 19, 24, 30};
*/

/*****************************************************************************************************
 **** @defgroup: unsigned char* decrypt_token(unsigned char* key, unsigned char* token_data)
 **** @brief   : sts_token	解密
 **** @param    unsigned char* key		meter_key(HEX)
 **** @param    char* token_data		token(HEX)
 **** @return   unsigned char*		解密后的数据
******************************************************************************************************/
unsigned char* decrypt_token(unsigned char* key, unsigned char* token_data)
{
    static unsigned char permuted_data[8];
    static unsigned char new_key[8];
    static unsigned char new_data[8];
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

/*
---------------------------------------------------------------------------
 key rotation right - rotate the key 12 bits right. Takes the key
 and returns the rotated key
---------------------------------------------------------------------------
*/
unsigned char * rotate_key_right(unsigned char* key)
{
    static unsigned char rotated_meter_key[8];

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

/*
---------------------------------------------------------------------------
 substitution pocess - see IEC62055-41 6.5.4.2
---------------------------------------------------------------------------
*/
unsigned char * substitution(unsigned char* raw_data, unsigned char * key, unsigned char action)
{
    static unsigned char substituted_data[8];
    unsigned char data_nibbles[16];
    unsigned char key_nibbles[16];
    int i;
    unsigned char comp;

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

/*
---------------------------------------------------------------------------
 permutation process - see IEC62055-41 6.5.4.3
---------------------------------------------------------------------------
*/
unsigned char * permutation(unsigned char* raw_data, unsigned char action)
{
    static unsigned char permuted_data[8];
    unsigned char p_table_val, bit_val, byte_count, bit_pos;
    unsigned char new_bit_pos, i;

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

/*
---------------------------------------------------------------------------
 key rotation right process - see IEC62055-41 7.3.3.4
---------------------------------------------------------------------------
*/
unsigned char * key_rotation_right(unsigned char* meter_key)
{
    static unsigned char rotated_key_right[8];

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
uint8_t check_ValidationResult (int tid)
{
    uint8_t i;
    uint8_t tid_his_buf[1024];
    sts_write_index_read();
    uint16_t readnum = sts_soe_data.write_index;


    if(sts_soe_data.write_max_flag)
        readnum = SAVE_TID_MAX_CNT;

    sts_soe_his_tid_read(tid_his_buf); // 获取历史的tid数据

    for(i = 0; i < readnum; i++)	// 遍历 tid, 查询是否使用过
    {

        if( tid == *( (int *) (tid_his_buf +  i * sizeof(int) ) ) )
        {
            // token 使用过
            sts_token_data.ValidationResult = UsedError;

            //used
            log_print(LL_ALL, "Token UsedError !");
            return 0;
        }
    }

    if(tid < EEPROM_STS_SAVE_DATA.min_tid)	// old
    {
        // token 过时
        sts_token_data.ValidationResult = OldError;
        log_print(LL_ALL, "Token OldError !\r\n");
        return 0;
    }

    return 1;
}




void sts_ns_delay (void)
{
    if(kct_change_flag)
    {
        if(++kct_timecnt > EEPROM_STS_SAVE_DATA.kct_timeout)
        {
            kct_timecnt = 0;
            kct_change_flag = 0;

            kct1_done = 0;
            kct2_done = 0;
            log_print(LL_ALL, "Token KCT Timeout !");
        }
    }
}

static mtimer_handle_t mtimer_handle_sts_ns_delay;


/*
sts token 相关数据初始化'
*/
void sts_token_init (void)
{
    g_mtimer_info.creat(&mtimer_handle_sts_ns_delay, sts_ns_delay, 1000, 1000);
}





/* 计算token中的amount */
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


/*
校验token的crc
1：失败   0：成功
*/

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
        log_print(LL_ALL, "Token CRCError !");
        return 1;
    }

    return 0;
}



/*****************************************************************************************************
 **** @defgroup: unsigned char DecryptToken(char *token,char *key)
 **** @brief   : sts_token	解密接口
 **** @param   : char *token		token，十进制字符串				eg:55363104363571328371
 **** @param    char *key		meterkey，十六进制字符串			eg:E653341F9D5BF36F
 **** @return   0：失败   1：成功
******************************************************************************************************/
unsigned char DecryptToken(char *token,char *key)
{
	uint32_t i;
	int amount=0, tid=0,random=0,token_class=0,subclass=0;

	uint8_t token_type = KWH;
	uint8_t tr[3]={0};

	uint8_t decrypted_token[8] = {0};
	uint8_t hex_token[10]={0};
	uint8_t meter_key[8]={0};
	uint8_t dec_token[8]={0};
	char token_str[18]={0};

	uint8_t control[8]={0};
	static int kenho=0,kenlo=0,kt=0,KRN=0;
	int KEN=0,ti=0;

	static uint8_t NKLO[15]={0};
	static uint8_t NKHO[15]={0};
	static uint8_t NKMO1[15]={0};
	static uint8_t NKMO2[15]={0};
	static uint8_t SGCLO[15]={0};
	static uint8_t SGCHO[15]={0};

	int m_code;
	static int RO=0,RES=0;

	//判断token的长度
	if(strlen(token) != 20)
	{
		sts_token_data.ValidationResult = TokenError;
		return 0;
	}
		
	//判断key的长度
	if(strlen(key) != 16)
	{
		sts_token_data.ValidationResult = MeterkeyError;
		return 0;
	}
		
	//清空数据结构体
	memset((uint8_t *)&sts_token_data,0,sizeof(sts_token_t));

	//将十进制字符串转换为十六进制字符串
	decimal_to_hex(token, token_str);

	//将字符串存进数组中(HEX)
	str_hex(token_str,hex_token);
	str_hex(key,meter_key);

	// extract the class bits from token1
	tr[0] = hex_token[0];
	tr[1] = (hex_token[5]>>4 & 0x01);
	tr[2] = (hex_token[5]>>3 & 0x01);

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

	token_class = hex_token[0]&0x03;

	// remove the first two bits from the 66 bits for all tokens
	for(i=0;i<8;i++)
		hex_token[i] = hex_token[i+1];

	memcpy(hex_token,hex_token,8);   // re-constitute the hex bytes (only 8 now)

	if(token_class !=1)     // not encrypted if class is 1
	{
		// EA07-STA
		memcpy(decrypted_token,decrypt_token(meter_key, hex_token),8);

		log_print(LL_ALL , "decrypted_token:%02X%02X%02X%02X%02X%02X%02X%02X\r\n",decrypted_token[0],decrypted_token[1],decrypted_token[2],decrypted_token[3]
																	,decrypted_token[4],decrypted_token[5],decrypted_token[6],decrypted_token[7]);

		subclass = (decrypted_token[0]>>4);
		if(subclass > 3 && subclass <8 && token_class == 0)       // currency token
			token_type = CURRENCY;
		else
			token_type = KWH;

		if(token_class != 3)      // no crc in class 3 (I think!)
		{
			//6.3.7 CRC: CyclicRedundancyCode
			if(sts_token_cal_crc(decrypted_token,token_class))
				return 0;
		}
	}

	// now check the class and subclass to format the displays
	if(token_class == 0)
	{
		if(subclass > 3 && subclass <8)	//货币，暂时不用
			token_type = CURRENCY;
		else if(subclass >= 0 &&subclass <4)
			token_type = KWH;
		else
		{
			sts_token_data.TokenResult = FunctionError;
			log_print(LL_ALL, "Token FunctionError !\r\n");
			return 0;
		}

		random = decrypted_token[0]&0x0f;

		tid = decrypted_token[1];
		tid = tid<<8 | decrypted_token[2];
		tid = tid<<8 | decrypted_token[3];

				//检查token有效性
		if(check_ValidationResult(tid) == 0)
			return 0;

		if(token_type == KWH)
		{

			sts_soe_data.Soe_TID = tid;	// tid数据

			//计算amount
			amount = token_get_amount(decrypted_token);

			if(amount + MainData.current_credit * 10 > EEPROM_STS_SAVE_DATA.MaxCredit)
			{ // 充值后超过最大充值数量, 因为充值的单位是0.1
				sts_token_data.TokenResult = OverflowError;
				log_print(LL_ALL , "Token OverflowError !");
				return 0;
			}


			if(subclass == 0)
				strcpy(sts_token_data.unit,"0.1kWh");//电
			if(subclass == 1)
				strcpy(sts_token_data.unit,"0.1kL");//水
			if(subclass == 2)
				strcpy(sts_token_data.unit,"0.1M3");//气
			if(subclass == 3)
				strcpy(sts_token_data.unit,"0.1min");//时间
		}
		else
		{
			sts_token_data.TokenResult = FunctionError;
			log_print(LL_ALL , "Token FunctionError !");
			return 0;
		}

		//DDTK无法用来充值 6.5.2.3.3 Page-47
		if(EEPROM_STS_SAVE_DATA.KeyType == DDTK)
		{
			sts_token_data.ValidationResult = DDTKError;
			log_print(LL_ALL , "Token DDTKError !");
			return 0;
		}

		//only for TCT-01 6.5.2.4 Page-49
		if(EEPROM_STS_SAVE_DATA.KeyType == DCTK)
		{
			sts_token_data.ValidationResult = DDTKError;
			log_print(LL_ALL ,"Token KeyTypeError !");
			return 0;
		}

		sts_token_data.amount = amount;
		// 等待充值标记打开
		METER_TOKEN_CREDIT_AMOUNT_WAIT_SAVE_FLAG = 1;

		return 1;
	}


	if(token_class == 1)
	{
		// check crc
		if(sts_token_cal_crc(hex_token,token_class))
			return 0;

		subclass = (hex_token[0]>>4);

		control[0] = hex_token[0]&0x0f;
		control[1] = hex_token[1];
		control[2] = hex_token[2];
		control[3] = hex_token[3];
		control[4] = hex_token[4];

		m_code = hex_token[5];

		if(EEPROM_STS_SAVE_DATA.m_code != m_code)//test
		{
			sts_token_data.AuthenticationResult = MfrCodeError;
			log_print(LL_ALL ,"Token MfrCodeError!");
			return 0;
		}

		if(subclass == 0)
		{
			uint32_t datal = control[1]<<24 | control[2]<<16 | control[3]<<8 | control[4];
			uint8_t datah = control[0];
			if(datah == 0x0F && datal == 0xFFFFFFFF)
			{
				log_print(LL_ALL ,"1.Latch");
				log_print(LL_ALL ,"2.LCD Display Full");//屏幕全显
				log_print(LL_ALL ,"3.Display cumulative consumption");//在屏幕中显示累计用电量或用水量
				log_print(LL_ALL ,"4.KRN:%d",EEPROM_STS_SAVE_DATA.KRN);
				log_print(LL_ALL ,"5.TI:%d",EEPROM_STS_SAVE_DATA.TariffRate);
				log_print(LL_ALL ,"10.Ver :%s ",YAX_SOFTWARE_VERSION);
				log_print(LL_ALL ,"14.EA-07");
				log_print(LL_ALL ,"15.KCT:02");
				log_print(LL_ALL ,"16.SGC:%d",EEPROM_STS_SAVE_DATA.SGC);
				log_print(LL_ALL ,"17.KEN:%d",EEPROM_STS_SAVE_DATA.KEN);
				log_print(LL_ALL ,"18.DRN:%s",EEPROM_STS_SAVE_DATA.DRN);
			}
			else if(datal & (0x01 << 0))
			{
				log_print(LL_ALL ,"1.Latch");
			}
			else if(datal & (0x01 << 1))
			{
				log_print(LL_ALL ,"2.LCD Display Full");
			}
			else if(datal & (0x01 << 2))//累计用电量
			{
				log_print(LL_ALL ,"3.Display cumulative consumption");
			}
			else if(datal & (0x01 << 3))
			{
				log_print(LL_ALL ,"4.KRN:%d",EEPROM_STS_SAVE_DATA.KRN);
			}
			else if(datal & (0x01 << 4))
			{
				log_print(LL_ALL ,"5.TI:%d",EEPROM_STS_SAVE_DATA.TariffRate);
			}
			else if(datal & (0x01 << 5))
			{
				sts_token_data.TokenResult = FunctionError;
				log_print(LL_ALL ,"6.Token FunctionError !");
				return 0;
			}
			else if(datal & (0x01 << 6))
			{
				sts_token_data.TokenResult = FunctionError;
				log_print(LL_ALL ,"7.Token FunctionError !");
				return 0;
			}
			else if(datal & (0x01 << 7))
			{
				sts_token_data.TokenResult = FunctionError;
				log_print(LL_ALL ,"8.Token FunctionError !");
				return 0;
			}
			else if(datal & (0x01 << 8))
			{
				sts_token_data.TokenResult = FunctionError;
				log_print(LL_ALL ,"9.Token FunctionError !");
				return 0;
			}
			else if(datal & (0x01 << 9))
			{
				log_print(LL_ALL ,"10.Ver :%s ",YAX_SOFTWARE_VERSION);
				return 0;
			}
			else if(datal & (0x01 << 10))
			{
				sts_token_data.TokenResult = FunctionError;
				log_print(LL_ALL ,"11.Token FunctionError !");
				return 0;
			}
			else if(datal & (0x01 << 11))
			{
				sts_token_data.TokenResult = FunctionError;
				log_print(LL_ALL ,"12.Token FunctionError !");
				return 0;
			}
			else if(datal & (0x01 << 12))
			{
				sts_token_data.TokenResult = FunctionError;
				log_print(LL_ALL ,"13.Token FunctionError !");
				return 0;
			}
			else if(datal & (0x01 << 13))
			{
				log_print(LL_ALL ,"14.EA-07");
				return 0;
			}
			else if(datal & (0x01 << 14))
			{
				log_print(LL_ALL ,"15.KCT:02");
				return 0;
			}
			else if(datal & (0x01 << 15))
			{
				log_print(LL_ALL ,"16.SGC:%d",EEPROM_STS_SAVE_DATA.SGC);
				return 0;
			}
			else if(datal & (0x01 << 16))
			{
				log_print(LL_ALL ,"17.KEN:%d",EEPROM_STS_SAVE_DATA.KEN);
				return 0;
			}
			else if(datal & (0x01 << 17))
			{
				log_print(LL_ALL ,"18.DRN:%s",EEPROM_STS_SAVE_DATA.DRN);
				return 0;
			}
			else
			{
				sts_token_data.TokenResult = FunctionError;
				log_print(LL_ALL ,"Token FunctionError !");
				return 0;
			}
		}
		else
		{
			sts_token_data.TokenResult = FunctionError;
			log_print(LL_ALL ,"Token FunctionError !");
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
		subclass = (decrypted_token[0]>>4);

		//only for TCT-01 6.5.2.4 Page-49
		if(EEPROM_STS_SAVE_DATA.KeyType == DCTK)
		{
			sts_token_data.TokenResult = KeyTypeError;
			log_print(LL_ALL ,"Token KeyTypeError !");
			return 0;
		}

		static uint8_t dtc1_kt = 0;

		//注：当subclass=3，subclass=4，subclass=8，subclass=9时，为修改SectionDecoderKey功能
		if(subclass==3)   //1stKCT
		{
			memcpy(dec_token,decrypted_token,8);

			kt = dec_token[1]& 0x03;//子密钥
			dtc1_kt = 1;

			//6.5.2.4 Tab26
			if((EEPROM_STS_SAVE_DATA.KeyType != DITK && kt == DITK) || (EEPROM_STS_SAVE_DATA.KeyType == DUTK && kt == DCTK))
			{
				kct1_done = 0;
				sts_token_data.TokenResult = KeyTypeError;
				log_print(LL_ALL ,"Token KeyTypeError !");
				return 0;
			}

			//only for TCT-01
			if((kt == DCTK && EEPROM_STS_SAVE_DATA.KeyType <= DCTK)||(kt==DUTK && EEPROM_STS_SAVE_DATA.KeyType==DCTK)||(kt==DDTK && EEPROM_STS_SAVE_DATA.KeyType==DCTK))
			{
				kct1_done = 0;
				sts_token_data.TokenResult = KeyTypeError;
				log_print(LL_ALL ,"Token KeyTypeError !");
				return 0;
			}

			//6.5.2.3.3
			if(EEPROM_STS_SAVE_DATA.KeyType == DDTK && kt == DCTK)
			{
				kct1_done = 0;
				sts_token_data.ValidationResult = DDTKError;
				log_print(LL_ALL ,"Token DDTKError !");
				return 0;
			}

			kct1_done = 1;

			kenho = dec_token[0]&0x0f;     // key expiry high order bits
			KRN = dec_token[1]>>4;         // key revision number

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

		if(subclass==4)   //2ndKCT
		{
			//输入过kct1，再判断kt值
			if(dtc1_kt)
			{
				dtc1_kt = 0;
				if(kt == DCTK)
				{
					sts_token_data.TokenResult = KeyTypeError;
					log_print(LL_ALL ,"Token KeyTypeError !");
					return 0;
				}

				//6.5.2.4 Tab26
				if((EEPROM_STS_SAVE_DATA.KeyType != DITK && kt == DITK) || (EEPROM_STS_SAVE_DATA.KeyType == DUTK && kt == DCTK))
				{
					kct1_done = 0;
					sts_token_data.TokenResult = KeyTypeError;
					log_print(LL_ALL ,"Token KeyTypeError !");
					return 0;
				}

				//only for TCT-01
				if((kt == DCTK && EEPROM_STS_SAVE_DATA.KeyType <= DCTK )||(kt==DUTK && EEPROM_STS_SAVE_DATA.KeyType==DCTK )||(kt==DDTK && EEPROM_STS_SAVE_DATA.KeyType==DCTK))
				{
					kct1_done = 0;
					sts_token_data.TokenResult = KeyTypeError;
					log_print(LL_ALL ,"Token KeyTypeError !");
					return 0;
				}

				//6.5.2.3.3
				if(EEPROM_STS_SAVE_DATA.KeyType == DDTK && kt == DCTK)
				{
					kct1_done = 0;
					sts_token_data.ValidationResult = DDTKError;
					log_print(LL_ALL ,"Token DDTKError !");
					return 0;
				}
			}

			memcpy(dec_token,decrypted_token,8);

			kct2_done = 1;

			ti = dec_token[1];   // tariff index
			kenlo = dec_token[0]&0x0f;     // key expiry low order bits

			NKLO[0] = dec_token[2];
			NKLO[1] = dec_token[3];
			NKLO[2] = dec_token[4];
			NKLO[3] = dec_token[5];
		}

		if(subclass==8)   //KCT3
		{
			memcpy(dec_token,decrypted_token,8);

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
				SGCLO[0] = (dec_token[0]&0x0f)<<4 | (dec_token[1]>>4);
				SGCLO[1] = (dec_token[1] & 0x0f)<<4 | (dec_token[2]>>4);
				SGCLO[2] = (dec_token[2] & 0x0f)<<4 | (dec_token[3]>>4);
			}

		}

		if(subclass==9)   //KCT4
		{
			memcpy(dec_token,decrypted_token,8);

			kct4_done = 1;
			// extract all the data

			SGCHO[0] = dec_token[0] & 0x0f;
			SGCHO[1] = dec_token[1];
			NKMO1[0] = dec_token[2];
			NKMO1[1] = dec_token[3];
			NKMO1[2] = dec_token[4];
			NKMO1[3] = dec_token[5];
		}

		if(!(kct1_done || kct2_done || kct3_done || kct4_done))     //是一些常规功能，例如修改一些参数
		{
			random = decrypted_token[0]&0x0f;
			tid = decrypted_token[1];
			tid = tid<<8 | decrypted_token[2];
			tid = tid<<8 | decrypted_token[3];

			//计算得到amount
			amount = token_get_amount(decrypted_token);
			uint16_t data = decrypted_token[4]<<8 | decrypted_token[5];

			if(check_ValidationResult(tid) == 0)
				return 0;

			//需要根据不同功能做出相应的处理
			if(subclass == 0)//MaximumPowerLimit
			{
				EEPROM_STS_SAVE_DATA.MaxCredit = amount;
				DataLayer_operation(MAINDATA_WRITE , DATALAYER_OPERATION_sts_config_data);
				log_print(LL_ALL , "Set MaximumPower Limit:%d",amount);
			}
			else if (subclass == 1)//ClearCredit，清除余额吧
			{
				//6.3.13 Table 23
				if(data == 0)
				{
					uint8_t zeroArr[100] = {0};
					int addr = 0;
					// 清除余额
					MainData.current_credit = 0;
					DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_sts_curr_credit);

					// 历史总credit金额清空
					EEPROM_STS_TOKEN_DATA.total_credit = 0;
					DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_sts_total_credit_his);

					// credit token 清空
					addr = FLASH_STS_CREDIT_HIS_TOKEN_ADDR ;
					flash_Write(zeroArr, addr, FLASH_STS_CREDIT_HIS_TOKEN_SIZE);

					// 清除充值金额
					addr = FLASH_STS_CREDIT_DATA_HIS_ADDR;
					flash_Write(zeroArr, addr, 20);

					// 更新 credit token 总数量
					EEPROM_STS_TOKEN_DATA.credit_token_total_num = 0 ;
					DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_sts_kwh_token_num_his);


					log_print(LL_ALL , "Clear Electricity Credit");
				}
				else if(data == 0xFFFF)
				{
					MainData.current_credit = 0;
					DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_sts_curr_credit);
					log_print(LL_ALL ,"Clear All Credit");
				}
				else
				{
					sts_token_data.TokenResult = RangeError;
					log_print(LL_ALL ,"Token RangeError! ");
					return 0;
				}
			}
			else if (subclass == 2)//TariffRate
			{
				if(data<1 || data>99)
				{
					sts_token_data.TokenResult = RangeError;
					log_print(LL_ALL ,"Token RangeError! ");
					return 0;
				}
				EEPROM_STS_SAVE_DATA.TariffRate = data;
				DataLayer_operation(MAINDATA_WRITE , DATALAYER_OPERATION_sts_config_data);

				log_print(LL_ALL ,"TariffRate");
				return 0;
			}
			else if (subclass == 5)//ClearTamperCondition
			{
				sts_token_data.TokenResult = FunctionError;
				log_print(LL_ALL ,"Token FunctionError !");
				return 0;
			}
			else if (subclass == 6)//MaxPhasePowerUnbal
			{
				sts_token_data.TokenResult = FunctionError;
				log_print(LL_ALL ,"Token FunctionError !");
				return 0;
			}
			else if (subclass == 7)//WaterMeterFactor
			{
				sts_token_data.TokenResult = FunctionError;
				log_print(LL_ALL ,"Token FunctionError !");
				return 0;
			}
			else if (subclass == 10)//Extended Token Set
			{
				//STS202-5
				uint8_t Index,FlagValue;
				uint16_t FlagIndex,ControlValue;
				Index = decrypted_token[4]>>2;

				log_print(LL_ALL ,"Index    :%d",Index);
				if(Index == 63)
				{
					FlagIndex = (((decrypted_token[4]&0x03)<<8)|(decrypted_token[5]&0xFE))>>1;
					FlagValue = decrypted_token[5]&0x01;
					log_print(LL_ALL ,"FlagIndex:%d",FlagIndex);
					log_print(LL_ALL ,"FlagValue:%d",FlagValue);
				}
				else if(Index <= 62)
				{
					ControlValue = ((decrypted_token[4]&0x03)<<8)|decrypted_token[5];
					log_print(LL_ALL ,"ControlValue:%d",ControlValue);
				}
				else
				{
					sts_token_data.TokenResult = FormatError;
					log_print(LL_ALL ,"Token FormatError! ");
					return 0;
				}

				log_print(LL_ALL ,"Extended Token Set");
			}
			else if (subclass == 11)//Reserved for Prop Use
			{
				sts_token_data.TokenResult = FunctionError;
				log_print(LL_ALL ,"Token FunctionError !");
				return 0;
			}
			else
			{
				sts_token_data.TokenResult = FunctionError;
				log_print(LL_ALL ,"Token FunctionError !");
				return 0;
			}

			//这里已经成功，存储token soe参数
			sts_token_save_soe_data(tid);
		}

		//当修改了KCT1或KCT2中的某一个参数时，应开始超时计数
		if((kct1_done + kct2_done) == 1)
		{
			kct_change_flag = 1;
			kct_timecnt = 0;

			if(kct1_done == 1)
			{
				sts_token_data.TokenResult = KCT1;
				log_print(LL_ALL ,"1stKCT ");
				return 0;
			}
			if(kct2_done == 1)
			{
				sts_token_data.TokenResult = KCT2;
				log_print(LL_ALL ,"2ndKCT ");
				return 0;
			}
		}

		if(kct1_done && kct2_done)    //是修改keychange token功能
		{
			uint8_t longflag = 0;
			uint32_t xfer_sgc=0;
			char new_key[20]={0};

			KEN = kenho<<4 | kenlo;
			memcpy(new_key,NKHO,4);

			if(kct3_done && !kct4_done)
			{
				xfer_sgc = (uint32_t)(SGCLO[0]<<16) + (uint32_t)(SGCLO[1]<<8) + (uint32_t)(SGCLO[2]);
				EEPROM_STS_SAVE_DATA.SGC = xfer_sgc;
			}

			if(kct3_done && kct4_done)
			{
				longflag = 1;
				memcpy(&new_key[4],NKMO2,4);
				memcpy(&new_key[8],NKMO1,4);
				xfer_sgc = (uint32_t)(SGCHO[0]<<20) + (uint32_t)(SGCHO[1]<<12) + (uint32_t)(SGCLO[0]<<8) + (uint32_t)(SGCLO[1]);
				EEPROM_STS_SAVE_DATA.SGC = xfer_sgc;
			}

			if(longflag)//基本是EA11用到
			{
				memcpy(&new_key[12],NKLO,4);
			}
			else
			{
				memcpy(&new_key[4],NKLO,4);
				sprintf(EEPROM_STS_SAVE_DATA.meter_key,"%02X%02X%02X%02X%02X%02X%02X%02X",new_key[0],new_key[1],new_key[2],new_key[3],new_key[4],new_key[5],new_key[6],new_key[7]);
			}

			//清除内存中存储的TID值
			if(RO == 1)
			{
				uint8_t tid_data[1024] = {0};

				// 清除index 和 flag
				sts_soe_data.Soe_TID = 0;
				sts_soe_data.write_index = 0;
				sts_soe_data.write_max_flag = 0;
				sts_write_index_write();

				// 清除历史tid
				DataLayer_storage_write( TOKEN_TID_ADDR , (uint8_t *)&tid_data , TOKEN_HIS_TID_BUFFER_SIZE );


				log_print(LL_ALL , "Clear TID SOE !");
			}

			kct1_done = 0;
			kct2_done = 0;
			kct_change_flag = 0;
			kct_timecnt = 0;
			dtc1_kt = 0;

			EEPROM_STS_SAVE_DATA.KRN = KRN;
			EEPROM_STS_SAVE_DATA.KEN = KEN;
			//修改成功后给父密钥值
			EEPROM_STS_SAVE_DATA.KeyType = kt;
			DataLayer_operation(MAINDATA_WRITE , DATALAYER_OPERATION_sts_config_data);

			log_print(LL_ALL ,"Key Change Done !");
		}
	}

	//class = 3预留
	if(token_class == 3)// reserved token class - no crc!
	{
		subclass = (decrypted_token[0]>>4);

		control[0] = decrypted_token[0]&0x0f;
		control[1] = decrypted_token[1];
		control[2] = decrypted_token[2];
		control[3] = decrypted_token[3];
		control[4] = decrypted_token[4];
		control[5] = decrypted_token[5];
		control[6] = decrypted_token[6];
		control[7] = decrypted_token[7];

		sts_token_data.TokenResult = FunctionError;
		log_print(LL_ALL ,"Token FunctionError !");
		return 0;
	}



	return 0;
}

/*****************************************************************************************************
 **** @brief   : CRC16     check
******************************************************************************************************/
#define MODBUS_CRC_SEED_VALUE	(0xFFFF)
#define MODBUS_POLY_VALUE		(0xa001)
void token_calc_crc(uint8_t *data,uint32_t datalen,uint16_t *crc)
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

/*****************************************************************************************************
 **** @defgroup: void decimal_to_hex(const char* decimal_str, char* hex)
 **** @brief   : 字符转换
 **** @param    const char* decimal_str   十进制字符串				eg:55363104363571328371
 **** @param    char* hex                十六进制字符串			eg:E653341F9D5BF36F
 **** @return   NULL
******************************************************************************************************/
void decimal_to_hex(const char* decimal_str, char* hex) {
    char hex_digits[] = "0123456789ABCDEF";
    int len = strlen(decimal_str);
    int remainder = 0;
    int hex_pos = 0;  // 初始值为 0
    char temp[100];  // 临时存储字符串

    // 处理特殊情况：输入为0
    if (strcmp(decimal_str, "0") == 0) {
        hex[0] = '0';
        hex[1] = '\0';
        return;
    }

    // 创建一个副本，避免直接修改输入字符串
    strcpy(temp, decimal_str);

    // 循环直到所有数字处理完毕
    while (strcmp(temp, "0") != 0) {
        remainder = 0;
        // 对每一位进行除法操作
        for (int i = 0; i < len; i++) {
            int current_digit = (temp[i] - '0') + remainder * 10;
            temp[i] = (current_digit / 16) + '0';
            remainder = current_digit % 16;
        }

        // 确保不会超出 hex 数组的边界
        if (hex_pos < 18) {
            hex[hex_pos++] = hex_digits[remainder];  // 将余数转换为十六进制字符
        } else {
            break;
        }

    }

    // 反转十六进制字符串
    for (int i = 0; i < hex_pos / 2; i++) {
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
void str_hex (char *str,uint8_t *hex)
{
	uint8_t i,hex_tmp;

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






/**
 *@fn:	void sts_update_meter_key (void)
 *@brif:	根据表号来更新 key
 *@param:
 *@return:
 *@retval:
 */
void sts_update_meter_key(void)
{
//	uint8_t meterbuf[13] = {0};
//	char sts_meter_buf[17] = {0};
//	// 复制表号
//	memcpy(meterbuf ,MainData.meter_info.meter_num , sizeof(MainData.meter_info.meter_num) );
//	log_print(LL_ALL , "meter num:%s" , meterbuf);

////	sprintf(sts_meter_buf,"ABCD%s", meterbuf );

////	strncpy(EEPROM_STS_SAVE_DATA.meter_key ,sts_meter_buf , strlen(sts_meter_buf) );
////	DataLayer_operation(MAINDATA_WRITE , DATALAYER_OPERATION_sts_config_data);

////	generateMeterKey(meterbuf, 13, (uint8_t*)sts_meter_buf);
//	strncpy(EEPROM_STS_SAVE_DATA.meter_key ,sts_meter_buf , strlen(sts_meter_buf) );
//	
//	log_print(LL_ALL , "sts_meter key:%s" , EEPROM_STS_SAVE_DATA.meter_key);
//	
	
}





//存token 条数和 tid记录
void sts_token_save_soe_data (int tid)
{

	sts_soe_tid_write(sts_soe_data.Soe_TID);

	WDT_Clear();

	// 增加index 长度, 并判断是否写满
	if(++sts_soe_data.write_index >= SAVE_TID_MAX_CNT)
	{
		sts_soe_data.write_index = 0;
		sts_soe_data.write_max_flag = 1;
	}
	sts_write_index_write();

}


/*****************************************************************************************************
 **** @brief   : sts_write_index 存储函数
******************************************************************************************************/
void sts_write_index_read(void)
{
    uint32_t addr = TOKEN_TID_NUMS_ADDR;
    int data_num =  TOKEN_TID_NUM_SIZE;
    DataLayer_storage_read( addr, (uint8_t *)&sts_soe_data, data_num);	// 读取tid
}

void sts_write_index_write(void)
{
   	uint32_t addr = TOKEN_TID_NUMS_ADDR ;  // 获取 tid_num 地址
		int data_num = TOKEN_TID_NUM_SIZE;

		DataLayer_storage_write( addr , (uint8_t *)&sts_soe_data  , data_num );
}


/*****************************************************************************************************
 **** @brief   : sts_soe_tid 存储函数
******************************************************************************************************/

void  sts_soe_his_tid_read(uint8_t * receive_data)
{
    uint32_t addr = TOKEN_TID_ADDR;
    int data_num =  TOKEN_HIS_TID_BUFFER_SIZE;
    DataLayer_storage_read( addr, receive_data, data_num);	// 读取tid

}

// 单条tid数据存储
void sts_soe_tid_write(int  tid_data)
{
    uint32_t addr = TOKEN_TID_ADDR +  sts_soe_data.write_index * sizeof(int);  // 获取写入新tid的起始地址
		int data_num = TOKEN_TID_DATA_SIZE;


		DataLayer_storage_write( addr , (uint8_t *)&tid_data , data_num );
}

// 历史tid数据清除
void sts_his_tid_buffer_clear(uint8_t * zero_arr)
{
		uint32_t addr = TOKEN_TID_ADDR;
		int data_num = TOKEN_HIS_TID_BUFFER_SIZE;
		DataLayer_storage_write( addr , zero_arr , data_num );

}



// token 接收处理完毕之后的工作
void handle_token_resolve_flag(void)
{
	if(METER_TOKEN_CREDIT_AMOUNT_WAIT_SAVE_FLAG)
	{
		METER_TOKEN_CREDIT_AMOUNT_WAIT_SAVE_FLAG = 0;
		// 清除充值金额
		charge_credit = 0;
		charge_credit = sts_token_data.amount / 10.0 ;
		// 当前 credit 余额更新
		MainData.current_credit += charge_credit;
		DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_sts_curr_credit);

		// 历史总credit金额更新
		EEPROM_STS_TOKEN_DATA.total_credit += charge_credit;
		DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_sts_total_credit_his);

		// 保存充值金额
		FLASH_DataLayer_operation(flash_MAINDATA_WRITE, flash_DATALAYER_OPERATION_sts_kwh_credit_his);
		charge_credit = 0;

		// 信令令牌保存
		FLASH_DataLayer_operation(flash_MAINDATA_WRITE, flash_DATALAYER_OPERATION_sts_credit_token_his);


		// 更新 credit token 总数量
		EEPROM_STS_TOKEN_DATA.credit_token_total_num += 1;
		DataLayer_operation(MAINDATA_WRITE, DATALAYER_OPERATION_sts_kwh_token_num_his);

		//这里已经成功，存储token soe参数
		sts_token_save_soe_data(sts_soe_data.Soe_TID);
		WDT_Clear();

		memset(sts_token, 0, 20);	// 在这里清除sts_token, 等待存储完了之后再清除
		log_print(LL_ALL , "User Purchases:%d(%s)",sts_token_data.amount, sts_token_data.unit);


		pwd_check_and_write_response();	// 发送密码验证响应
	}
}









