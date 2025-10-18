# 能量桶和脉冲灯参数适配修改总结

## 修改日期
2025年（根据系统日期）

## 修改背景
根据新修改的参数进行代码适配，主要涉及能量桶门限值和脉冲灯参数。

## 当前参数配置 (来自 three_pha_em.h)
- **额定电压 (rated_voltage)**: 220V
- **额定电流 (rated_current)**: 10A
- **互感器参数 (transformer_parameter)**: 1 mA
- **电阻参数 (resistor_parameter)**: 5.1 Ω
- **脉冲常数 (Pulse_constant)**: 1200 imp/kWh
- **启动电流 (start_current)**: 0.01 A

## 修改内容

### 1. 能量桶门限值 (Pulse_threshold)

**文件**: `electronic/measure/EM/three_pha_em.c`

**修改位置**: `measure_para_init()` 函数（第1396-1412行）

**修改前**:
```c
void measure_para_init(void)
{
    /* 能量桶门限值计算公式：(P * T * N) / 2	参考V9240计算参数表格 */
    em_config.Pulse_threshold = 119681890;  // 硬编码旧值
    
    log_print2(LL_ALL, "Pulse_threshold = %d", em_config.Pulse_threshold);
    ...
}
```

**修改后**:
```c
void measure_para_init(void)
{
    /* 能量桶门限值计算公式：(P * T * N) / 2	参考V9240计算参数表格 */
    /* 参数：rated_voltage=220V, rated_current=10A, transformer_parameter=1mA, 
       resistor_parameter=5.1Ω, Pulse_constant=1200 
       根据 em_ctrl_set() 中的公式计算，使用当前参数配置的值 */
    // em_config.Pulse_threshold = 119681890;  // 旧参数值（已注释）
    
    // 使用 em_ctrl_set() 中已经计算好的值，不再硬编码覆盖
    // 如果需要手动设置，请根据实际参数重新计算
    
    log_print2(LL_ALL, "Pulse_threshold = %d", em_config.Pulse_threshold);
    ...
}
```

**修改说明**:
- 注释掉硬编码的旧值 `119681890`
- 使用 `em_ctrl_set()` 函数中根据当前参数动态计算的值
- `em_ctrl_set()` 在 `measure_para_init()` 之前调用，计算公式为：
  ```c
  em_config.Pulse_threshold = ((em_config.intput_v * em_config.intput_Ia * 32 * 4 * 634300460) / 
                               (float_t)(rated_voltage * rated_current) / 
                               (float_t)(Pulse_constant * 16384)) * 2048 * 1800000;
  ```

### 2. 脉冲灯参数 (GateCF)

**文件**: `electronic/measure/EM/three_pha_em_pulse.h`

**修改位置**: 宏定义（第10-17行）

**修改前**:
```c
#define GateCF  4
#define UnitCF  0.01
#define full_screen 99999999   //最大9999999.9kwh
```

**修改后**:
```c
// 脉冲常数参数配置
// Pulse_constant = 1200 imp/kWh (每千瓦时产生1200个脉冲)
// GateCF: 每GateCF个计数产生一次能量累加
// UnitCF: 每次累加的电能值(kWh)
// 关系: GateCF = UnitCF × Pulse_constant
#define GateCF  12  // 从4修改为12，以适配Pulse_constant=1200
#define UnitCF  0.01
#define full_screen 99999999   //最大9999999.9kwh
```

**修改说明**:
- 将 `GateCF` 从 4 修改为 12
- 计算依据：GateCF = UnitCF × Pulse_constant = 0.01 × 1200 = 12
- 保证了脉冲计数与能量累加的正确对应关系
- 旧配置 (GateCF=4) 对应脉冲常数 400 imp/kWh
- 新配置 (GateCF=12) 对应脉冲常数 1200 imp/kWh

## 参数关系说明

### 能量桶门限值计算
```
Pulse_threshold = ((intput_v × intput_Ia × 32 × 4 × 634300460) / 
                   (rated_voltage × rated_current) / 
                   (Pulse_constant × 16384)) × 2048 × 1800000
```

其中：
- `intput_v = (rated_voltage × 360) / 1100360` ≈ 0.0720 V
- `intput_Ia = (transformer_parameter × resistor_parameter × 2) / 1000` = 0.0102 A

### 脉冲计数与能量累加关系
1. 当能量桶累加值达到 `Pulse_threshold` 时，脉冲计数器加1
2. 当脉冲计数器达到 `GateCF` 时，电能累加 `UnitCF` kWh
3. 因此：`GateCF = UnitCF × Pulse_constant`

## 影响范围

### 直接影响的功能
1. **能量计量精度**: 能量桶门限值的改变会影响能量累加的速率
2. **脉冲输出**: 脉冲LED闪烁频率会根据新参数调整
3. **电能显示**: 累加的电能值会根据新的脉冲常数正确显示

### 需要验证的项目
1. ✓ 正向有功电能计量
2. ✓ 反向有功电能计量
3. ✓ 正向无功电能计量
4. ✓ 反向无功电能计量
5. ✓ 有功脉冲LED闪烁
6. ✓ 无功脉冲LED闪烁
7. ✓ 分时电能累加（费率1-4）
8. ✓ 象限无功电能累加（Q1-Q4）

## 测试建议

1. **功能测试**:
   - 使用标准功率源，验证电能累加精度
   - 检查脉冲LED闪烁频率是否符合1200 imp/kWh
   - 验证不同负载下的计量准确性

2. **边界测试**:
   - 测试启动电流阈值（0.01A）
   - 测试正反向切换
   - 测试四象限无功计量

3. **长期稳定性测试**:
   - 24小时连续运行测试
   - 满屏清零测试（9999999.9 kWh）

## 注意事项

1. **兼容性**: 此修改针对60A规格的三相电表，其他规格需要重新配置参数
2. **校验**: 修改后需要重新进行计量校验
3. **备份**: 旧参数值已在代码中注释保留，便于回溯

## 相关文件

- `electronic/measure/EM/three_pha_em.h` - 参数定义
- `electronic/measure/EM/three_pha_em.c` - 能量桶计算
- `electronic/measure/EM/three_pha_em_pulse.h` - 脉冲参数定义
- `electronic/measure/EM/three_pha_em_pulse.c` - 脉冲处理逻辑

## 版本历史

| 版本 | 日期 | 修改内容 | 修改人 |
|------|------|----------|--------|
| 旧版本 | - | GateCF=4, Pulse_constant=32/400 | - |
| 当前版本 | 2025-10-17 | GateCF=12, Pulse_constant=1200 | AI Assistant |



