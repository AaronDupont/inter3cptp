# 分析两个成功案例的校验算法

# 案例1：校验码 0x12
data1 = [
    0x68, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x68, 
    0x02, 0x1c, 
    0x33, 0x33, 0x85, 0x82, 
    0x33, 0x33, 0x43, 0x34, 0x33, 0x33, 0x43, 0x34, 0x33, 0x33, 0x43, 0x34, 
    0x33, 0x83, 0x33, 0x83, 0x33, 0x83, 
    0x33, 0x55, 0x33, 0x55, 0x33, 0x55
]
checksum1 = 0x12

# 案例2：校验码 0xDF
data2 = [
    0x68, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x68, 
    0x02, 0x1C, 
    0x34, 0x33, 0x85, 0x82, 
    0x33, 0x33, 0x88, 0x33, 0x33, 0x33, 0x88, 0x33, 0x33, 0x33, 0x88, 0x33, 
    0x33, 0x83, 0x33, 0x83, 0x33, 0x83, 
    0x33, 0x55, 0x33, 0x55, 0x33, 0x55
]
checksum2 = 0xDF

# 目标数据：需要计算校验码
target_data = [
    0x68, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x68, 
    0x02, 0x1C, 
    0x33, 0x33, 0x85, 0x82, 
    0x33, 0x33, 0x66, 0x33, 0x33, 0x33, 0x66, 0x33, 0x33, 0x33, 0x66, 0x33, 
    0x83, 0x34, 0x83, 0x34, 0x83, 0x34, 
    0x33, 0x55, 0x33, 0x55, 0x33, 0x55
]

print("=" * 60)
print("案例1分析:")
print("数据:", ' '.join([f'{x:02X}' for x in data1]))
print(f"已知校验码: 0x{checksum1:02X} ({checksum1})")
sum1 = sum(data1)
print(f"累加和: {sum1} (0x{sum1:X})")
print(f"累加和 % 256: {sum1 % 256} (0x{sum1 % 256:02X})")
print(f"累加和 & 0xFF: {sum1 & 0xFF} (0x{sum1 & 0xFF:02X})")

print("\n" + "=" * 60)
print("案例2分析:")
print("数据:", ' '.join([f'{x:02X}' for x in data2]))
print(f"已知校验码: 0x{checksum2:02X} ({checksum2})")
sum2 = sum(data2)
print(f"累加和: {sum2} (0x{sum2:X})")
print(f"累加和 % 256: {sum2 % 256} (0x{sum2 % 256:02X})")
print(f"累加和 & 0xFF: {sum2 & 0xFF} (0x{sum2 & 0xFF:02X})")

print("\n" + "=" * 60)
print("尝试各种算法匹配:")
print()

# 尝试各种可能
algorithms = []

# 标准累加和模256
if (sum1 % 256 == checksum1) and (sum2 % 256 == checksum2):
    algorithms.append(("累加和模256", lambda d: sum(d) % 256))
    
# 从某个位置开始
for start in range(10):
    s1 = sum(data1[start:]) % 256
    s2 = sum(data2[start:]) % 256
    if s1 == checksum1 and s2 == checksum2:
        algorithms.append((f"从索引{start}开始累加模256", lambda d, st=start: sum(d[st:]) % 256))
        print(f"✓ 匹配: 从索引{start}开始累加模256")

# XOR
xor1 = 0
for b in data1:
    xor1 ^= b
xor2 = 0
for b in data2:
    xor2 ^= b
if xor1 == checksum1 and xor2 == checksum2:
    def xor_func(d):
        result = 0
        for b in d:
            result ^= b
        return result
    algorithms.append(("XOR校验", xor_func))
    print(f"✓ 匹配: XOR校验")

# 差分分析
print("\n" + "=" * 60)
print("数据差异分析:")
for i in range(min(len(data1), len(data2))):
    if data1[i] != data2[i]:
        print(f"  索引 {i}: 0x{data1[i]:02X} -> 0x{data2[i]:02X} (差值: {data2[i] - data1[i]})")

print(f"\n累加和差值: {sum2 - sum1}")
print(f"校验码差值: {checksum2 - checksum1} (0x{(checksum2 - checksum1) & 0xFF:02X})")

if algorithms:
    print("\n" + "=" * 60)
    print("找到匹配的算法，计算目标数据的校验码:")
    for name, func in algorithms:
        result = func(target_data)
        print(f"\n使用 {name}:")
        print(f"  目标数据校验码: 0x{result:02X} ({result})")
        print(f"  完整指令: FE FE FE FE {' '.join([f'{x:02X}' for x in target_data])} {result:02X} 16")
else:
    print("\n未找到标准算法匹配，需要更多数据样本")
    print(f"\n目标数据累加和: {sum(target_data)} (0x{sum(target_data):X})")
    print(f"目标数据累加和%256: {sum(target_data) % 256} (0x{sum(target_data) % 256:02X})")


