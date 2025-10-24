#define _STS_C
#include "main.h"


uint8_t  Class;                 //令牌类型
uint8_t  SubClass;              //令牌子类型
uint32_t tidbuf;

uint32 max_power;             	//最大功率阀值hex
uint32 max_power_bcd;			//最大功率阀值,bcd
S_Process_Result T_state;		//令牌状态,用于显示
S_DecoderTransferKey  key; 		//解码器密钥

/*****************************************************************************************************
Name: KEN_judge
Function:密钥期满判断
Input:    TID
Output:   nothing
Note:     return--1:密钥期满，0--密钥期未满
*****************************************************************************************************/
uint8_t KEN_judge(uint8_t *TOKEN)
{
    if (key.KEN)
    {
        if (TOKEN[6] > key.KEN)
        {
            return 1;
        }
        else
        {
            return 0;
        }
    }

    return 0;
}

/*****************************************************************************************************
Name: TID_Roll
Function:令牌验证
Input: 令牌数据元
Output:
Note: 设解码器第一段、第二段不需要验证TID.
		f--0:正常滚动   f--1:RO为1，擦除tid
*****************************************************************************************************/
void TID_Roll(uint8_t *TOKEN, uint8_t f)
{
    if (!f)
    {
        if (tid.Valid_num < 50)  		//未绕圈
        {
            tid.buf[tid.Pos_num] = tidbuf;
            tid.Pos_num++;
            tid.Valid_num++;
        }
        else  					//绕圈时，覆盖最小的TID
        {
            if (tid.Valid_num >= 50)
            {
                tid.Valid_num = 50;
            }

            tid.buf[tid.Pos_num] = tidbuf;
        }

        //	    SaveEepromData_X(E2_TID,(uchar *)&tid,sizeof(tid));       //加载TID
    }
    else
    {
        memset(tid.buf, 0x00, sizeof(tid));	//清TID
        //	    SaveEepromData_X(E2_TID,(uchar *)&tid,sizeof(tid));	//加载TID
    }
}


/*****************************************************************************************************
Name: Token_Validate
Function:令牌验证
Input: 令牌数据元
Output:
Note: 设解码器第一段、第二段不需要验证TID.DDTK_Error/Used_Error/Old_ERR/KeyExpired_Error
        return--0:令牌验证正确，1--令牌验证错误
*****************************************************************************************************/
uint8 Token_Validate(uint8 *TOKEN)
{
    uint8 i;
    uint32 min;
    S_CLR_Credit  *tokenbuf4;

    //0类和2类令牌必须验证TID
    if ((Class == 0) || (Class == 2))
    {
        if (Class == 0)   //0类，默认密钥不可用于信用传输
        {
            if (!SubClass)   // subclass 为0 , 电能信用
            {
                if (key.KT == 1)  	// 秘钥KT = 1, 不能传输信用
                {
                    T_state.bit.DDTK_Error = 1;
                    return 1;
                }
            }
            else     // 子类型非0 , 直接验证错误
            {
                T_state.bit.Reject = 1;
                return 1;
            }
        }
        else  			// 2类, 表专用管理
        {
            if (SubClass > 4)   // 子类型大于4 ,直接报错
            {
                T_state.bit.Reject = 1;
                return 1;
            }
            else if (SubClass == 2)  	// 子类型为2 , 设置通信费率 直接报错
            {
                T_state.bit.Reject = 1;
                return 1;
            }
            else if (SubClass == 1)  	//子类型 1, 清信用
            {
                tokenbuf4 = (S_CLR_Credit *)TOKEN;

                if (tokenbuf4->REG[0] != 0x00 && tokenbuf4->REG[0] != 0xff)
                {
                    T_state.bit.Reject = 1;
                    return 1;
                }

                if (tokenbuf4->REG[1] != 0x00 && tokenbuf4->REG[1] != 0xff)
                {
                    T_state.bit.Reject = 1;
                    return 1;
                }
            }
        }
    }
    else if (Class == 1)     // class 1 类型
    {
        if (SubClass > 2)
        {
            T_state.bit.Reject = 1;
            return 1;
        }
    }
    else if (Class >= 3)
    {
        T_state.bit.Reject = 1;
        return 1;
    }

    if (Class != 1)
    {
        if ((SubClass != 3) && (SubClass != 4))   //非设解码器密钥
        {
            min = tid.buf[0];
            tid.Pos_num = 0;

            for (i = 0; i < tid.Valid_num; i++)
            {
                if (tidbuf == tid.buf[i])
                {
                    T_state.bit.Used_Error = 1; //令牌已经使用过
                    return 1;
                }

                if (tid.Valid_num >= 50)
                {
                    if (min > tid.buf[i])
                    {
                        min = tid.buf[i];
                        tid.Pos_num = i;
                    }
                }
                else
                {
                    tid.Pos_num = tid.Valid_num;

                    if (min > tid.buf[i])
                    {
                        min = tid.buf[i];
                    }
                }
            }

            tid.Min = min;

            if (tidbuf < tid.Min)                   //陈旧错误
            {
                T_state.bit.Old_ERR = 1;
                return 1;
            }

            if (KEN_judge(TOKEN))                   //密钥期满错误
            {
                T_state.bit.KeyExpired_Error = 1;
                return 1;
            }
        }
    }

    return 0;
}

/*****************************************************************************************************
Name: Key_Change
Function:密钥更改
Input:
Output:
Note:  return 0 --接受密钥更改；1--拒绝密钥更改
*****************************************************************************************************/
void Key_Change(uint8 *TOKEN)
{
    S_Set_1st_DecoderKey *tokenbuf1;
    S_Set_2nd_DecoderKey *tokenbuf2;
    tokenbuf1 = (S_Set_1st_DecoderKey *)key.buf1;
    tokenbuf2 = (S_Set_2nd_DecoderKey *)key.buf2;
    uint8 result = 0;
    //    result = KeyRuleCheck(key.KT,tokenbuf1->KT);//密钥更改规则检查。0对1错

    if (!result)                            //密钥规则检查正确，擦除两个解码器
    {
        key.KT = tokenbuf1->KT;
        key.KRN = tokenbuf1->KRN;
        key.TI_NUM = tokenbuf2->TI_num;
        key.RO = tokenbuf1->RO;
        key.RES = tokenbuf1->RES;
        key.KEN = (uint8)(tokenbuf1->KENHO << 4) + (uint8)tokenbuf2->KENLO;
        FCpyTMem(key.d_key, tokenbuf2->NKLO, 4);
        FCpyTMem(key.d_key + 4, tokenbuf1->NKHO, 4);
        //        SaveEepromData_X(E2_KEY,key.d_key,sizeof(key));
        key.DK_2_accept = 0;
        key.DK_1_accept = 0;
        key.DK_change_delay = 0;
        key.DK_incomplete = 0;
        T_state.bit.Accept = 1;

        if (key.DK_Order == 1)
        {
            T_state.bit._1stKCT = 1;
        }
        else
        {
            T_state.bit._2ndKCT = 1;
        }

        if (tokenbuf1->RO)  			//滚动密钥位
        {
            tidbuf = 0;
            TID_Roll(TOKEN, 1);
        }
    }
    else  				//密钥更改检查不通过，只擦除最后一个设解码器
    {
        /*
        		if(key.DK_Order==1)
        		{
        		T_state.bit._1stKCT = 1;
         		key.DK_1_accept = 1;
        		key.DK_2_accept = 0;
        		}
        		else
        		{
        		T_state.bit._2ndKCT = 1;
         		key.DK_1_accept = 0;
        		key.DK_2_accept = 1;
        		}
        */
        key.DK_incomplete = 0;
        key.DK_1_accept = 0;
        key.DK_2_accept = 0;
        key.DK_change_delay = 0;
        T_state.bit.Accept = 0;
        T_state.bit.KeyType_Error = 1;
        T_state.bit.Need_1st = 0;
        T_state.bit.Need_2nd = 0;
    }
}

/*****************************************************************************************************
Name: Token_Result
Function:密钥执行结果
Input:
Output:
Note:0--成功；1-- 错误
*****************************************************************************************************/
void Token_Result(uint8 *TOKEN)
{
    int32 value;
    uint32 regvalue = 0;
    S_Set_1st_DecoderKey  *tokenbuf1;
    S_Set_2nd_DecoderKey  *tokenbuf2;
    S_CLR_TamperCondition  *tokenbuf3;

    if (Class == 0)                             //信用传递
    {
        if (!SubClass)
        {
            regvalue = TOKEN[2] + ((uint16)(TOKEN[3]) << 8);
            //	        value = (exp32(regvalue))*10 + Credit;                //计算传递量，单位0.01度

            if ((value < 0) || ((value) > MAX_CREDIT))
            {
                T_state.bit.Overflow_Error = 1;
            }
        }
    }
    else if (Class == 2)
    {
        if (SubClass == 3)  	//设解码器
        {
            tokenbuf1 = (S_Set_1st_DecoderKey *)TOKEN;

            if (tokenbuf1->KRN > 9)  	//KRN，
            {
                T_state.bit.Range_Error = 1;
            }

            if ((tokenbuf1->RO != 0) && (tokenbuf1->RO != 1))
            {
                T_state.bit.Range_Error = 1;
            }

            if ((tokenbuf1->KT != 0) && (tokenbuf1->KT > 3))
            {
                T_state.bit.Range_Error = 1;
            }
        }
        else if (SubClass == 4)
        {
            tokenbuf2 = (S_Set_2nd_DecoderKey *)TOKEN;

            if ((tokenbuf2->TI_num > 99) && (tokenbuf2->TI_num != 0))  		//TI
            {
                T_state.bit.Range_Error = 1;
            }
        }
        else if (SubClass == 5)  	//清窃电
        {
            tokenbuf3 = (S_CLR_TamperCondition *)TOKEN;

            if ((tokenbuf3->Pad[0] != 0) || (tokenbuf3->Pad[1] != 0))   //Pad
            {
                T_state.bit.Range_Error = 1;
            }
        }
    }
}

/*****************************************************************************************************
Name: APDU_Extraction
Function:从中提取APDU
Input:    TCDU
Output:
Note:
*****************************************************************************************************/
void APDU_Extraction(uint8 *TOKEN)
{
    uint8 digit = 0;                        //tokenbuf0-8:低字节到高字节
    Class = (TOKEN[3] & b_0001_1000) >> 3;  //提取令牌类型位,27、28位
    TOKEN[3] = TOKEN[3] & b_1110_0111;      //清27、28位
    digit |= TOKEN[8] & b_0000_0011;        //提取，64、65位
    TOKEN[3] = TOKEN[3] | (digit << 3);     //完成位替换

    if (Class != 1)                         //测试令牌不需要解密
    {
        //        StaDecoder(TOKEN, key.d_key);       //令牌解密
    }

    TOKEN[8] = Class;
    SubClass = (TOKEN[7] & b_1111_0000) >> 4; //提取令牌子类型
    tidbuf = (TOKEN[4] + ((uint32)(TOKEN[5]) << 8) //提取TID
              + ((uint32)(TOKEN[6]) << 16));
}

/*****************************************************************************************************
Name: CREDIT_Proc
Function:执行信用传输令牌
Input:    令牌TOKEN
Output:
Note:
*****************************************************************************************************/
void CREDIT_Proc(uint8 *TOKEN)
{
    S_TransferCredit  *tokenbuf;
    uint32 value;
    tokenbuf = (S_TransferCredit *)TOKEN;
    //    value = exp32(tokenbuf->Amount);                //计算传递量，单位0.1度
    Credit += value * 10;
    //		hex4_bcd4_p(Credit,Credit_bcd);
    //    SaveEepromData_X(E2_Credit,(uchar *)&Credit, 4);
    T_state.bit.Accept = 1;
}

///*****************************************************************************************************
//Name: TEST_Proc_1
//Function:执行测试令牌,制造厂商代码8位
//Input:    令牌TOKEN
//Output:
//Note:
//*****************************************************************************************************/
//void TEST_Proc_1(uint8 *TOKEN)
//{
//    S_InitiateTest_1  * tokenbuf;

//    if(SubClass==0)                 //制造厂商代码为8bit
//    {
//        tokenbuf = (S_InitiateTest_1 *)TOKEN;

//        //所以bit均为1
//        if((tokenbuf->Control_low16._byte==0xffff)&&
//            (tokenbuf->Control_M16==0xffff) &&
//           (tokenbuf->Control_H4==0x0f))
//        {
//            //继电器测试
//            if(Relay_CMD.b_CMDSTATUS_close)
//            {
//				Relay_dly = 20;
//				Relay_CMD.b_CMD_open =1;
//				Relay_CMD.b_CMD_close = 0;

//				Relay_CMD.b_TEST_open= 0;
//				Relay_CMD.b_TEST_close = 1;
//            }
//            else
//            {
//				Relay_dly = 20;
//				Relay_CMD.b_CMD_open = 0;
//				Relay_CMD.b_CMD_close = 1;

//				Relay_CMD.b_TEST_open=1;
//				Relay_CMD.b_TEST_close =0;
//            }
//            //全显
//            lcd.dmode=DISP_TEST;
//            f0.b_updatelcd = 1;
//            lcd.t_disp = 1;
//            f0.b_turn_test =1;
//            //显示总电能

//            //显示KRN

//            //显示TI
//            T_state.bit.Accept = 1;

//        }
//        else if(tokenbuf->Control_low16._bit.b1)
//        {
//            //继电器测试
//            if(Relay_CMD.b_CMDSTATUS_close)
//            {
//				Relay_dly = 20;
//				Relay_CMD.b_CMD_open =1;
//				Relay_CMD.b_CMD_close = 0;

//				Relay_CMD.b_TEST_open= 0;
//				Relay_CMD.b_TEST_close = 1;
//            }
//            else
//            {
//				Relay_dly = 20;
//				Relay_CMD.b_CMD_open = 0;
//				Relay_CMD.b_CMD_close = 1;

//				Relay_CMD.b_CMD_open = 1;
//				Relay_CMD.b_CMD_close = 0;
//            }
//            T_state.bit.Accept = 1;
//        }
//        else if(tokenbuf->Control_low16._bit.b2)
//        {
//            //全显
//    		lcd.dmode=DISP_SCROLL;
//            lcd.t_disp = LCD_DISP_TIME*10;
//            lcd.index = 0;
//            f0.b_updatelcd = 1;
//            T_state.bit.Accept = 1;
//        }
//        else if(tokenbuf->Control_low16._bit.b3)
//        {
//            //显示总电能
//    		lcd.dmode = DISP_SCROLL;
//            lcd.index = 1;
//            lcd.t_disp = LCD_DISP_TIME*10;
//            f0.b_updatelcd = 1;
//            T_state.bit.Accept = 1;
//        }
//        else if(tokenbuf->Control_low16._bit.b4)
//        {
//            //显示KRN
//    		lcd.dmode = DISP_SCROLL;
//            lcd.index = 2;
//            lcd.t_disp = LCD_DISP_TIME*10;
//            f0.b_updatelcd = 1;
//            T_state.bit.Accept = 1;
//        }
//        else if(tokenbuf->Control_low16._bit.b5)
//        {
//            //显示TI
//    		lcd.dmode =DISP_SCROLL;
//            lcd.index = 3;
//            lcd.t_disp = LCD_DISP_TIME*10;
//            f0.b_updatelcd = 1;
//            T_state.bit.Accept = 1;
//        }
//        else if(tokenbuf->Control_low16._bit.b7)
//        {
//            //显示最大功率限额
//    		lcd.dmode = DISP_SCROLL;
//            lcd.index = 4;
//            lcd.t_disp = LCD_DISP_TIME*10;
//            f0.b_updatelcd = 1;
//            T_state.bit.Accept = 1;
//        }
//        else if(tokenbuf->Control_low16._bit.b10)
//        {
//            //显示软件版本号
//    		lcd.dmode = DISP_SCROLL;
//            lcd.index = 5;
//            lcd.t_disp = LCD_DISP_TIME*10;
//            f0.b_updatelcd = 1;
//            T_state.bit.Accept = 1;
//        }
//        else    //其余测试指令暂不支持
//        {
//            T_state.bit.Reject = 1;
//			T_state.bit.Accept = 0;
//        }
//    }
//}

///*****************************************************************************************************
//Name: TEST_Proc_2
//Function:执行测试令牌,制造厂商代码16位
//Input:    令牌TOKEN
//Output:
//Note:
//*****************************************************************************************************/
//void TEST_Proc_2(uint8 *TOKEN)
//{
//    S_InitiateTest_2 xdata *tokenbuf_2;

//    if(SubClass==1)                 //制造厂商代码为8bit
//    {
//        tokenbuf_2 = (S_InitiateTest_2 *)TOKEN;

//        //所以bit均为1
//        if((tokenbuf_2->Control_low16._byte==0xffff)&&
//            (tokenbuf_2->Control_M8==0xff) &&
//           (tokenbuf_2->Control_H4==0x0f))
//        {
//			//继电器测试
//            if(Relay_CMD.b_CMDSTATUS_close)
//            {
//				Relay_dly = 20;
//				Relay_CMD.b_CMD_open =1;
//				Relay_CMD.b_CMD_close = 0;

//				Relay_CMD.b_TEST_open= 0;
//				Relay_CMD.b_TEST_close = 1;
//            }
//            else
//            {
//				Relay_dly = 20;
//				Relay_CMD.b_CMD_open = 0;
//				Relay_CMD.b_CMD_close = 1;

//				Relay_CMD.b_CMD_open = 1;
//				Relay_CMD.b_CMD_close = 0;
//            }

//            //全显
//            lcd.dmode=DISP_TEST;
//            lcd.index = 0;
//            f0.b_updatelcd = 1;
//            lcd.t_disp = 1;
//            f0.b_turn_test =1;

//            //显示总电能

//            //显示KRN

//            //显示TI
//            T_state.bit.Accept = 1;
//        }
//        else if(tokenbuf_2->Control_low16._bit.b1)
//        {
//            //继电器测试
//            if(Relay_CMD.b_CMDSTATUS_close)
//            {
//				Relay_dly = 20;
//				Relay_CMD.b_CMD_open =1;
//				Relay_CMD.b_CMD_close = 0;
//				Relay_CMD.b_TEST_open= 0;
//				Relay_CMD.b_TEST_close = 1;
//            }
//            else
//            {
//				Relay_dly = 20;
//				Relay_CMD.b_CMD_open = 0;
//				Relay_CMD.b_CMD_close = 1;

//				Relay_CMD.b_CMD_open = 1;
//				Relay_CMD.b_CMD_close = 0;
//            }
//            T_state.bit.Accept = 1;
//        }
//        else if(tokenbuf_2->Control_low16._bit.b2)
//        {
//            //全显
//    		lcd.dmode=DISP_SCROLL;
//            lcd.t_disp = LCD_DISP_TIME*10;
//            lcd.index = 0;
//            f0.b_updatelcd = 1;
//            T_state.bit.Accept = 1;
//        }
//        else if(tokenbuf_2->Control_low16._bit.b3)
//        {
//            //显示总电能
//    		lcd.dmode = DISP_SCROLL;
//            lcd.index = 1;
//            lcd.t_disp = LCD_DISP_TIME*10;
//            f0.b_updatelcd = 1;
//            T_state.bit.Accept = 1;
//        }
//        else if(tokenbuf_2->Control_low16._bit.b4)
//        {
//            //显示KRN
//    		lcd.dmode = DISP_SCROLL;
//            lcd.index = 2;
//            lcd.t_disp = LCD_DISP_TIME*10;
//            f0.b_updatelcd = 1;
//            T_state.bit.Accept = 1;
//        }
//        else if(tokenbuf_2->Control_low16._bit.b5)
//        {
//            //显示TI
//    		lcd.dmode =DISP_SCROLL;
//            lcd.index = 3;
//            lcd.t_disp = LCD_DISP_TIME*10;
//            f0.b_updatelcd = 1;
//            T_state.bit.Accept = 1;
//        }
//        else if(tokenbuf_2->Control_low16._bit.b7)
//        {
//            //显示最大功率限额
//    		lcd.dmode = DISP_SCROLL;
//            lcd.index = 4;
//            lcd.t_disp = LCD_DISP_TIME*10;
//            f0.b_updatelcd = 1;
//            T_state.bit.Accept = 1;
//        }
//        else if(tokenbuf_2->Control_low16._bit.b10)
//        {
//            //显示软件版本号
//    		lcd.dmode = DISP_SCROLL;
//            lcd.index = 5;
//            lcd.t_disp = LCD_DISP_TIME*10;
//            f0.b_updatelcd = 1;
//            T_state.bit.Accept = 1;
//        }
//        else //其他暂不支持
//        {
//            T_state.bit.Reject = 1;
//			T_state.bit.Accept = 0;
//        }
//    }
//}

/*****************************************************************************************************
Name: MPL_Proc
Function:执行设置最大功率阀值
Input:    令牌TOKEN
Output:
Note:
****************************************************************************************************
void MPL_Proc(uint8 *TOKEN)
{
    uint32 value0,value1;
    S_Set_MPL  *tokenbuf;

    tokenbuf = (S_Set_MPL *)TOKEN;
    value0 = exp32(tokenbuf->MPL[0]);                //计算传递量，单位0.1度
    value1 = exp32(tokenbuf->MPL[1]);
    max_power = (value1<<8)+value0;
    max_power_bcd = Hex2Bcd4(max_power);
    SaveEepromData_X(E2_MAX_POWER_BCD,(uchar *)&max_power_bcd,4);
    T_state.bit.Accept = 1;
}*/

/*****************************************************************************************************
Name: CLR_Credit
Function:清信用
Input:    令牌TOKEN
Output:
Note:
*****************************************************************************************************/
void CLR_Credit(uint8 *TOKEN)
{
    S_CLR_Credit *tokenbuf;
    tokenbuf = (S_CLR_Credit *)TOKEN;

    if ((!tokenbuf->REG[0]) && (!tokenbuf->REG[1]))   //清电量信用寄存器
    {
        Credit = 0;
        memset(Credit_bcd, 0x00, 4);
        //    	SaveEepromData_X(E2_Credit,(uchar *)&Credit, 4);
        T_state.bit.Accept = 1;
    }
    else if ((tokenbuf->REG[0] == 0xff) && (tokenbuf->REG[1] == 0xff))
    {
        Credit = 0;									//清全部信用寄存器
        memset(Credit_bcd, 0x00, 4);
        //    	SaveEepromData_X(E2_Credit,(uchar *)&Credit, 4);
        T_state.bit.Accept = 1;
    }
    else  										//其他及保留不支持
    {
        T_state.bit.Reject = 1;
        T_state.bit.Accept = 0;
    }
}

/*****************************************************************************************************
Name: SET_TI
Function:设置费率值
Input:    令牌TOKEN
Output:
Note:
*****************************************************************************************************/
void SET_TI(uint8 *TOKEN)		//保留令牌，不支持
{
    //    S_SET_TI xdata *tokenbuf;
    //    tokenbuf = (S_SET_TI *)TOKEN;
    //    key.TI_NUM = tokenbuf->Rate;
    T_state.bit.Function_Error = 1;
    T_state.bit.Accept = 0;
}

/*****************************************************************************************************
Name: SET_Decoder1
Function:设解码器第一段密钥
Input:    令牌TOKEN
Output:
Note:
*****************************************************************************************************/
void SET_Decoder1(uint8 *TOKEN)
{
    FCpyTMem(key.buf1, TOKEN, 8);
    key.DK_1_accept = 1;
    T_state.bit._1stKCT = 1;

    if ((key.DK_incomplete) && (key.DK_2_accept))
    {
        Key_Change(TOKEN);
    }
    else
    {
        key.DK_incomplete = 1; //临时接受
        key.DK_Order = 0;			//解码器第一段密钥最先接收
        key.DK_change_delay = TOKEN_KEY_DLY;  //10min,单位min,
        T_state.bit.Accept = 0;
        T_state.bit.Need_1st = 0;
        T_state.bit.Need_2nd = 1;
    }
}

/*****************************************************************************************************
Name: SET_Decoder2
Function:设解码器第二段密钥
Input:    令牌TOKEN
Output:
Note:
*****************************************************************************************************/
void SET_Decoder2(uint8 *TOKEN)
{
    FCpyTMem(key.buf2, TOKEN, 8);
    key.DK_2_accept = 1;
    T_state.bit._2ndKCT = 1;

    if ((key.DK_incomplete) && (key.DK_1_accept))
    {
        Key_Change(TOKEN);      //密钥更改
    }
    else
    {
        key.DK_incomplete = 1; //临时接受
        T_state.bit._2ndKCT = 1;
        T_state.bit.Accept = 0;
        key.DK_Order = 1;
        key.DK_change_delay = TOKEN_KEY_DLY;  //1min
        T_state.bit.Need_1st = 1;
        T_state.bit.Need_2nd = 0;
    }
}

/*****************************************************************************************************
Name: CLR_Tamper
Function:清窃电状态
Input:    令牌TOKEN
Output:
Note:
*****************************************************************************************************/
void CLR_Tamper(uint8 *TOKEN)
{
    //    f0.b_tamper = 0;
    T_state.bit.Accept = 1;
}

/*****************************************************************************************************
Name: STS_Status_Disp
Function:更新STS处理标志显示
Input:
Output:
Note:
*****************************************************************************************************/
void STS_Status_Disp(void)
{
    if ((T_state.bit.CRC_ERR) || (T_state.bit.Mfr_Error))
    {
        T_state.bit.CRC_ERR = 0;
        T_state.bit.Mfr_Error = 0;
        //		SetMessage("NO_AUTH",7,20,0);
        T_state.byte[0] = 0;
        T_state.byte[1] = 0;
    }
    else if (T_state.bit._1stKCT)           //临时接受
    {
        T_state.bit._1stKCT = 0;
        //		SetMessage("__1ST__",7,20,1);
    }
    else if (T_state.bit._2ndKCT)  		//临时接受
    {
        T_state.bit._2ndKCT = 0;
        //		SetMessage("__2ND__",7,20,1);
    }
    else if (T_state.bit.Need_1st)
    {
        T_state.bit.Need_1st = 0;
        //        SetMessage("NEED_1",6,50,1);
    }
    else if (T_state.bit.Need_2nd)
    {
        T_state.bit.Need_2nd = 0;
        //        SetMessage("NEED_2",6,50,1);
    }
    else if ((T_state.bit.Accept) && (Class != 1))  	//令牌成功接受
    {
        T_state.bit.Accept = 0;
        //        SetMessage("ACCEPT",6,20,0);
    }
    else if (T_state.bit.Reject)
    {
        T_state.bit.Reject = 0;
        //		SetMessage("REJECT",6,40,0);
    }
    else if ((T_state.bit.KeyType_Error) || ((T_state.bit.Range_Error)))  		//拒绝
    {
        if (T_state.bit.KeyType_Error)
        {
            T_state.bit.KeyType_Error = 0;
        }

        if (T_state.bit.Range_Error)
        {
            T_state.bit.Range_Error = 0;
        }

        //		SetMessage("REJECT",6,40,0);
    }
    else if (T_state.bit.Function_Error)
    {
        T_state.byte[0] = 0;
        T_state.byte[1] = 0;
        //		SetMessage("FUN_ERR",7,20,0);
    }
    else if (T_state.bit.KeyExpired_Error)
    {
        T_state.byte[0] = 0;
        T_state.byte[1] = 0;
        //		SetMessage("EP_ERR",6,20,0);
    }
    else if (T_state.bit.KeyType_Error)
    {
        T_state.byte[0] = 0;
        T_state.byte[1] = 0;
        //		SetMessage("KTP_ERR",6,20,0);
    }
    else if (T_state.bit.Old_ERR)
    {
        T_state.byte[0] = 0;
        T_state.byte[1] = 0;
        //		SetMessage("OLD_ERR",7,20,0);
    }
    else if (T_state.bit.Overflow_Error)
    {
        T_state.byte[0] = 0;
        T_state.byte[1] = 0;
        //		SetMessage("FLO_ERR",7,20,0);
    }
    //	else if(T_state.bit.Range_Error)
    //	{
    //		T_state.bit.Range_Error = 0;
    //		SetMessage("RANG_ERR",8,20,0);
    //	}
    else if (T_state.bit.Used_Error)
    {
        T_state.byte[0] = 0;
        T_state.byte[1] = 0;
        //		SetMessage("USED_ERR",8,20,0);
    }
    else if (T_state.bit.DDTK_Error)
    {
        T_state.byte[0] = 0;
        T_state.byte[1] = 0;
        //		SetMessage("DDT_ERR",7,20,0);
    }
    else if (T_state.bit.Format_Error)
    {
        T_state.byte[0] = 0;
        T_state.byte[1] = 0;
        //		SetMessage("FOR_ERR",7,20,0);
    }
}



/*****************************************************************************************************
Name: void sts_token_handle(uint8_t * token)
Function:  处理输入的20位 token, token是bcd码
Input:
Output:
Note:
*****************************************************************************************************/
void sts_token_handle(uint8_t * token)
{
    uint8_t i, j, data_index = 0;
    uint8_t zeroArr[100] = {0};
    int addr = 0;
    int parse_result;		
	
    // 如果token输入进来， 进行处理
    if (scan_token.enter == 1)
    {
        // 解析token
//        sts_update_meter_key();
        // 调用解析token 函数, 并处理
        parse_result = DecryptToken((char *)token, EEPROM_STS_SAVE_DATA.meter_key);
		
        if(parse_result != 1)
        {
            // token解析出现错误, 发送失败响应
            DLMS62056_token_fail_response();
        }

        Lcd_disp_mode = LCD_TOKEN_RESULT;
        uw_Delay_token_result_disp_1ms = 3000;	// 显示1s
		STS_LCD_Clean();
        sts_token_clear();
    }
}


//sts 输入token的清空
void sts_token_clear(void)
{
    memset(scan_token.buf, 0, sizeof(scan_token.buf));
    scan_token.len = 0;
    scan_token.len = 0;
    scan_token.k_disp_dly = 0;
    scan_token.k_timeout_dly = 0;
    scan_token.enter  = 0;

}











