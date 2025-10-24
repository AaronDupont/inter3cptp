/*****************************************************************************************************
****公司名称：■无锡中仪智能科技有限公司
****文件名称：■protest.c
****摘    要：■PCb测试模块，用于生产测试，验证各元器件初始化是否正常
****作    者：■Jay
******************************************************************************************************/
#include "protest.h"
#include "key.h"

#define MAX_ITEMS 20  // 最大编号数量

//uint8_t protest_open = 0;//测试开关

// 定义结构体
typedef struct {
    uint32_t id;      // 编号
    uint32_t status;  // 状态 (0 或 1)
} TestItem;

// 初始化测试项数组
TestItem test_items[MAX_ITEMS] = {
		{1006, 0},//计量运行状态检测
		{10060, 0},//A相计量状态
		{10061, 0},//B相计量状态
		{10062, 0},//C相计量状态
		{10063, 0},//D相计量状态
    {1001, 0},//红外检测
    {1002, 0},//MCU初始化
    {1003, 0},//计量芯片初始化
    {1004, 0},//EEPROM 初始化检测
    {1005, 0},//FLASH 初始化检测
		{1007, 0},//开盖按钮上部检测
		{1008, 0},//开盖按钮下部检测
		{1009, 0},//切屏按键检测
		{1010, 0},//编程按键检测
		{1011, 0},//电池状态检测
		{1012, 1},//485接口检测
		{10030, 0},//A相校表参数初始化
		{10031, 0},//B相校表参数初始化
		{10032, 0},//C相校表参数初始化
		{10033, 0},//D相校表参数初始化
		
};

// 根据编号查询状态
uint32_t get_status_by_id(uint32_t id) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (test_items[i].id == id) {
            return test_items[i].status;
        }
    }
    return 2;  // 未找到返回 2
}

// 根据编号修改状态
uint32_t set_status_by_id(uint32_t id, uint32_t new_status) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (test_items[i].id == id) {
            test_items[i].status = new_status;
            return 0;  // 修改成功
        }
    }
    return 2;  // 未找到返回 2
}

// 将状态值转换为二进制并输出为十六进制，返回一个3字节的hex数组
void output_hex(uint8_t hex_array[3]) {
    int binary_value = 0;
		if(MainData.power_up_para_init_flag == 0x88){//epprom检测处理
				set_status_by_id(1004, 1);
		}else{
				set_status_by_id(1004, 0);
		}
	
    // 将状态拼接成二进制
    for (int i = 0; i < MAX_ITEMS; i++) {
        binary_value |= (test_items[i].status & 0x01) << i;
    }

    // 把二进制值按每8位一组转换为十六进制，并存入数组
    hex_array[0] = (binary_value >> 16) & 0xFF;
    hex_array[1] = (binary_value >> 8) & 0xFF;
    hex_array[2] = binary_value & 0xFF;

}


/**********************************************************************
**函数原型:	void product_process(uint8_t choice,uint32_t proid,uint32_t new_status)
**函数作用:	工厂测试流程
**入口参数:	choice：检测项，proid：检测ID，new_status：状态：0/1
**出口参数:	无
************************************************************************/
uint32_t product_process(uint8_t choice,uint32_t proid,uint32_t new_status){
				if(choice !=3 && write_role == 0){//非测试模式下不允许执行
					return 0;
				}
				uint32_t status = 0;//状态
				switch (choice) {
            case 1:  // 查询状态
                status = get_status_by_id(proid);
                if (status == 2) {
										status = 0;
                }
								
                break;

            case 2:  // 修改状态
                set_status_by_id(proid, new_status);
								status = new_status;
								
                break;
						case 3:  // 修改状态
                set_status_by_id(proid, new_status);
								status = new_status;
								
                break;
        }

				return status;
}

//初始化
void product_test_init(void){
	write_role = 0;
}


