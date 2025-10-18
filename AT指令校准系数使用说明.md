# AT指令校准系数功能使用说明

## 功能概述

本次更新为电能表增加了三个可通过AT指令动态调整的校准系数：
- **电压校准系数** (`voltage_coefficient`)
- **电流校准系数** (`current_coefficient`)  
- **功率校准系数** (`power_coefficient`)

这些系数会在计算最终显示值时应用，用于精确校准电能表的测量精度。

---

## AT指令列表

### 1. 电压校准系数 (AT+VCOEF)

#### 查询当前系数
```
AT+VCOEF?
```
**返回示例：**
```
+VCOEF:1.0000
OK
```

#### 设置系数
```
AT+VCOEF=<coefficient>
```
**参数说明：**
- `coefficient`: 电压校准系数，范围：0.1 ~ 10.0，推荐范围：0.5 ~ 2.0
- 默认值：1.0（不做校准）

**使用示例：**
```
AT+VCOEF=1.05    // 将电压放大5%
AT+VCOEF=0.98    // 将电压缩小2%
```

---

### 2. 电流校准系数 (AT+ICOEF)

#### 查询当前系数
```
AT+ICOEF?
```
**返回示例：**
```
+ICOEF:1.0000
OK
```

#### 设置系数
```
AT+ICOEF=<coefficient>
```
**参数说明：**
- `coefficient`: 电流校准系数，范围：0.1 ~ 10.0，推荐范围：0.5 ~ 2.0
- 默认值：1.0（不做校准）

**使用示例：**
```
AT+ICOEF=1.02    // 将电流放大2%
AT+ICOEF=0.95    // 将电流缩小5%
```

---

### 3. 功率校准系数 (AT+PCOEF)

#### 查询当前系数
```
AT+PCOEF?
```
**返回示例：**
```
+PCOEF:1.0000
OK
```

#### 设置系数
```
AT+PCOEF=<coefficient>
```
**参数说明：**
- `coefficient`: 功率校准系数，范围：0.1 ~ 10.0，推荐范围：0.5 ~ 2.0
- 默认值：1.0（不做校准）

**使用示例：**
```
AT+PCOEF=1.03    // 将功率放大3%
AT+PCOEF=0.97    // 将功率缩小3%
```

---

## 校准原理

### 数据流程

```
V9240芯片寄存器值
    ↓
除以比例系数得到原始值 (zero_Vx, zero_Ix, zero_Px)
    ↓
掉零线检测和处理
    ↓
乘以校准系数
    ↓
EM_VALUE.X_Phase_parameter.Vx/Ix/Px (最终显示值)
    ↓
LCD显示 / 协议输出
```

### 计算公式

最终显示值的计算公式：

```c
// 电压
EM_VALUE.A_Phase_parameter.Va = zero_Va * em_config.voltage_coefficient;
EM_VALUE.B_Phase_parameter.Vb = zero_Vb * em_config.voltage_coefficient;
EM_VALUE.C_Phase_parameter.Vc = zero_Vc * em_config.voltage_coefficient;

// 电流
EM_VALUE.A_Phase_parameter.Ia = zero_Ia * em_config.current_coefficient;
EM_VALUE.B_Phase_parameter.Ib = zero_Ib * em_config.current_coefficient;
EM_VALUE.C_Phase_parameter.Ic = zero_Ic * em_config.current_coefficient;

// 功率
EM_VALUE.A_Phase_parameter.Pa = zero_Pa * em_config.power_coefficient;
EM_VALUE.B_Phase_parameter.Pb = zero_Pb * em_config.power_coefficient;
EM_VALUE.C_Phase_parameter.Pc = zero_Pc * em_config.power_coefficient;
```

---

## 数据持久化

所有校准系数会自动保存到EEPROM中，具体存储地址：

| 系数 | 存储地址 | 大小 | 枚举值 |
|-----|---------|------|--------|
| 电压系数 | `VOLTAGE_COEF_ADDR` | 4字节 | `DATALAYER_OPERATION_VOLTAGE_COEF` |
| 电流系数 | `CURRENT_COEF_ADDR` | 4字节 | `DATALAYER_OPERATION_CURRENT_COEF` |
| 功率系数 | `POWER_COEF_ADDR` | 4字节 | `DATALAYER_OPERATION_POWER_COEF` |

系统上电后会自动从EEPROM读取保存的系数值。

---

## 校准场景示例

### 场景1：电压偏高校准
标准电压表显示：220.0V  
本电表显示：222.2V  
偏差：+1%

**校准步骤：**
```
AT+VCOEF=0.99   // 缩小1%
```

### 场景2：电流偏低校准
标准电流表显示：5.000A  
本电表显示：4.950A  
偏差：-1%

**校准步骤：**
```
AT+ICOEF=1.01   // 放大1%
```

### 场景3：功率综合校准
标准功率表显示：1100W  
本电表显示：1080W  
偏差：-1.8%

**校准步骤：**
```
AT+PCOEF=1.018  // 放大1.8%
```

---

## 技术实现细节

### 修改的文件清单

1. **electronic/measure/EM/three_pha_em.h**
   - 在 `em_config_t` 结构体中添加三个校准系数变量

2. **electronic/data/DataLayer/datalayer.h**
   - 添加三个存储枚举定义：`DATALAYER_OPERATION_VOLTAGE_COEF` 等

3. **electronic/data/DataLayer/datalayer.c**
   - 添加读写处理逻辑（读取和写入EEPROM）

4. **electronic/data/DataLayer/eeprom.c**
   - 添加初始化默认值（首次上电时设置为1.0）

5. **electronic/measure/EM/three_pha_em.c**
   - 在三相电压、电流、功率计算处应用校准系数

6. **electronic/communicate/AT/at_extend_cmd.c**
   - 实现三个AT指令的查询和设置函数

---

## 注意事项

1. **系数范围限制**：系数值必须在 0.1 ~ 10.0 之间，超出范围会返回错误
2. **精度建议**：建议使用4位小数，如 `1.0123`
3. **三相独立**：虽然是一个系数，但会同时应用到A、B、C三相
4. **掉电保持**：系数保存在EEPROM中，掉电不丢失
5. **实时生效**：设置后立即生效，无需重启

---

## 故障排查

### 问题1：设置后不生效
**可能原因：**
- EEPROM写入失败
- 系统未读取最新值

**解决方法：**
1. 查询当前系数确认是否写入成功
2. 重启电能表后再次查询

### 问题2：提示参数超出范围
**原因：** 输入的系数不在 0.1 ~ 10.0 范围内

**解决方法：** 检查输入值，确保在有效范围内

---

## 版本历史

**v1.0 - 2025-01-XX**
- 初始实现，支持电压、电流、功率三个校准系数
- 支持AT指令查询和设置
- 数据持久化到EEPROM
- 应用到三相计量显示

---

## 技术支持

如有问题，请联系技术支持团队。


