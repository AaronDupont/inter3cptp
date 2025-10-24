//#include "mydlt645.h"
//#include "dlt645_api_07.h"

//#include "main.h"

//DLT645Data_t DLT645Data;

//#ifdef D07_DEBUG_ON
//void debug_switch(int show)
//{
//	g_need_pack_07 = show;
//}
//#endif



////unsigned char meter_num[12] = {'1', '6', '1', '6', '1', '1', '1', '2', '2', '3', '2', '0'};

//float voltage_a = 220.10;

//void DLT645_init(void)
//{
//	memset(&DLT645Data, 0, sizeof(DLT645Data));
//}

//void DLT645_program(void)
//{
//	dlt645_recv_progom();
//	dlt645_parse_progom(); //(DLT645Data.recv.len,(char *)&DLT645Data.recv.buf);
//}

//void dlt645_recv_progom(void)
//{
//	if (DLT645Data.recv.start)
//	{
//		if (!uw_Delay_Dlt645_1ms)
//		{
//			DLT645Data.recv.end = 1;
//			DLT645Data.recv.start = 0;
//		}
//	}
//}

//uint8_t dlt645_parse_progom(void) // uint32_t RecvLen,char * RecvBuf
//{
//	if (!DLT645Data.recv.end)
//	{
//		return 0;
//	}

//	DLT645Data.recv.end = 0;

//	uint32_t RecvLen;
//	char *RecvBuf;

//	int i, j = 0;
//	int ret = 0;
//	char buf[512] = {0};
//	int len = 0;
//	S_D07_UNPACK stUnPack = {0};

//	RecvLen = DLT645Data.recv.len;

//	DLT645Data.recv.len = 0;

//	RecvBuf = (char *)&DLT645Data.recv.buf;

//	for (i = 0; i < RecvLen; i++)
//	{
//		buf[i] = RecvBuf[i];
//	}

//	memset(RecvBuf, 0, RecvLen);

//	len = RecvLen;

//#ifdef DLT645_DEBUG
//	printf("\n[RECV]");
//	for (i = 0; i < len; i++)
//	{
//		printf("%02X", buf[i]);
//		// 此处可以换成别的串口发送函数，此程序为方便调试，统一用红外口；
//	}
//#endif

//	ret = unpack_d07_frame(buf, len, &stUnPack);

//	len = stUnPack.frame_len;

//	if (ret != E_D07_OK)
//	{
//#ifdef DLT645_DEBUG
//		printf("\n  解析出错! (error = %d : ", ret);
//		switch (ret)
//		{
//		case E_D07_ERRO_FRAME_UNCOMP:
//			printf("不完整的帧数据)\n");
//			break;
//		case E_D07_ERRO_FRAME_0x68:
//			printf("起始符 0x68 的位置不对)\n");
//			break;
//		case E_D07_ERRO_FRAME_CHECK_SUM:
//			printf("测试帧检验和不对)\n");
//			break;
//		case E_D07_ERRO_FRAME_END_0x16:
//			printf("测试帧结束符 0x16 不对)\n");
//			break;
//		case E_D07_ERRO_DIFF_NUM:
//			printf("表号不对\n");
//			break;
//		default:
//			printf("未知错误\n");
//			break;
//		}

//		printf("\n");
//#endif
//		return 1;
//	}
//	else
//	{
//#ifdef DLT645_DEBUG
//		printf("\n解析完成!");
//		printf("\n[SEND]");
//		for (i = 0; i < len; i++)
//		{
//			printf("%02X", buf[i]);
//			// 此处可以换成别的串口发送函数，此程序为方便调试，统一用红外口；
//		}		
//#endif
//		uart0_SendBuf((uint8_t *)buf,len);	//数据返回
//	}
//	return 0;
//}



