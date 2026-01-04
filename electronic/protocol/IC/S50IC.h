#ifndef __S50IC_H__
#define __S50IC_H__

#include "v_stdio.h"
#define IC_PREPAY	// 是否打开IC卡的预付费

#define IC_log_printf(...)				log_print(log_status.level,__VA_ARGS__)
#define IC_Config						MainData.prepay_info.ic_config





/*****************************************************************************************************
 **** @brief   : 端口定义
 ******************************************************************************************************/

#define S50IC_GPIO    GPIOF 
#define S50IC_GPIO_DATINITTYPE    GPIO_F  
#define S50IC_PIN   GPIO_Pin_1
#define S50IC_PIN_NUM	1	
#define S50IC_CTL(var) 						GPIO_WriteBit(GPIO_F, 1, var) 

/*****************************************************************************************************
 **** @brief   : 功能码及相关参数
******************************************************************************************************/
#define S50IC_SEND_BUF_LEN 64
#define S50IC_RECV_BUF_LEN 64


#define S50IC_FRAME_START           0x20
#define S50IC_FRAME_END             0x03
#define S50IC_READ_BLOCK     		0x22
#define S50IC_WRITE_BLOCK    	 	0x23
#define S50IC_READ_SECTOR           0x24
#define S50IC_WRITE_SECTOR          0x25
#define S50IC_MODIFY_PASSWORD       0x26

#define S50IC_SEQNR                   0          //数据交换包的序号
#define S50IC_COMMAND                 1          //命令字符  
#define S50IC_STATUS                  1          //状态字符
#define S50IC_LENGTH                  2          //数据的长度        
#define S50IC_DATA                    3          //数据字节




/*****************************************************************************************************
 **** @brief   : S50IC结构体定义
******************************************************************************************************/
typedef struct
{
//    uint32_t ic_serial;		//IC卡序列号
//    uint8_t password[6];        //IC卡密码
    uint8_t recv_cnt;				//接收字节数
    uint8_t recv_buff[S50IC_RECV_BUF_LEN];		//接收数据缓存
    uint8_t send_buff[S50IC_SEND_BUF_LEN];		//向IC卡写数据使用此缓存
    uint8_t data[48];           //读取IC卡后，返回的数据

    uint16_t recv_timeout_cnt;//超时判定时间
    uint8_t recv_timeout_startflag;//开始做超时判定
    uint8_t recv_down_flag;//接收完成

    uint16_t frame_end_time;//一帧数据结束时间

    uint8_t lock_flag;		//IC卡序列号匹配解锁

} S50IC_data_t;

typedef enum
{
    S50IC_ERR_OK = 0,
    S50IC_FRAME_FORMAT_ERR,
    S50IC_FRAME_XOR_ERR,
    S50IC_PASSWORD_ERR,
    S50IC_NO_CARD_ERR,
    S50IC_READ_ERR,
    S50IC_WRITE_ERR,
    S50IC_IC_SERIAL_ERR,
    S50IC_ERR,
} S50IC_ERR_CODE_t;


/*****************************************************************************************************
 **** @brief   : 变量声明
******************************************************************************************************/
extern S50IC_data_t g_s50ic_data;
extern uint8_t uart_ic_tx_wp;
extern uint8_t uart_ic_tx_rp;

/*****************************************************************************************************
 **** @brief   : 函数声明
******************************************************************************************************/
void s50ic_recv_byte(uint8_t ch);
void s50ic_start_timeout(void);

S50IC_ERR_CODE_t card_read_block(uint8_t block_id, uint8_t *password);
S50IC_ERR_CODE_t card_read_sector(uint8_t sector_id, uint8_t *password);
S50IC_ERR_CODE_t card_write_block(uint8_t block_id, uint8_t *password, uint8_t *write_data);
S50IC_ERR_CODE_t card_write_sector(uint8_t sector_id, uint8_t *password, uint8_t *write_data);
S50IC_ERR_CODE_t card_modify_sector_password(uint8_t sector_id, uint8_t *old_password, uint8_t *new_password);

void s50ic_send_data(uint8_t *data, uint8_t len);
uint8_t hexCharsToByte(const char *str);

void S50IC_Init(void);
void S50IC_perform(void);
void s50ic_check_recv_down(void);

void uart_ic_sendBuf(uint8_t *buff, uint8_t len);
void uart_ic_sendData(uint8_t ch);


#endif


