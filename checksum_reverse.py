# 反推校验算法
# 已知数据和正确的校验码

old_data = [
    0x68, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x68, 
    0x02, 0x1c, 
    0x33, 0x33, 0x85, 0x82, 
    0x33, 0x33, 0x43, 0x34, 0x33, 0x33, 0x43, 0x34, 0x33, 0x33, 0x43, 0x34, 
    0x33, 0x83, 0x33, 0x83, 0x33, 0x83, 
    0x33, 0x55, 0x33, 0x55, 0x33, 0x55
]

new_data = [
    0x68, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x68, 
    0x02, 0x1C, 
    0x33, 0x33, 0x85, 0x82, 
    0x33, 0x33, 0x66, 0x33, 0x33, 0x33, 0x66, 0x33, 0x33, 0x33, 0x66, 0x33, 
    0x83, 0x34, 0x83, 0x34, 0x83, 0x34, 
    0x33, 0x55, 0x33, 0x55, 0x33, 0x55
]

correct_checksum = 0x12

print("=== 尝试不同的校验算法 ===\n")

# 方法1: 标准累加和模256
checksum1 = sum(old_data) % 256
print(f"方法1 - 全部数据累加模256: 0x{checksum1:02X} ({checksum1})")
if checksum1 == correct_checksum:
    print("  ✓ 匹配!")
    new_checksum = sum(new_data) % 256
    print(f"  新数据校验码: 0x{new_checksum:02X}")

# 方法2: 从控制码开始（index 8）
checksum2 = sum(old_data[8:]) % 256
print(f"方法2 - 从控制码开始累加模256: 0x{checksum2:02X} ({checksum2})")
if checksum2 == correct_checksum:
    print("  ✓ 匹配!")
    new_checksum = sum(new_data[8:]) % 256
    print(f"  新数据校验码: 0x{new_checksum:02X}")

# 方法3: 只校验数据区（index 10开始）
checksum3 = sum(old_data[10:]) % 256
print(f"方法3 - 只数据区累加模256: 0x{checksum3:02X} ({checksum3})")
if checksum3 == correct_checksum:
    print("  ✓ 匹配!")
    new_checksum = sum(new_data[10:]) % 256
    print(f"  新数据校验码: 0x{new_checksum:02X}")

# 方法4: 累加和的低字节
total = sum(old_data)
checksum4 = total & 0xFF
print(f"方法4 - 累加和取低字节: 0x{checksum4:02X} ({checksum4}), 总和={total}")
if checksum4 == correct_checksum:
    print("  ✓ 匹配!")
    new_checksum = sum(new_data) & 0xFF
    print(f"  新数据校验码: 0x{new_checksum:02X}")

# 方法5: XOR校验
checksum5 = 0
for b in old_data:
    checksum5 ^= b
print(f"方法5 - XOR校验: 0x{checksum5:02X} ({checksum5})")
if checksum5 == correct_checksum:
    print("  ✓ 匹配!")
    new_checksum = 0
    for b in new_data:
        new_checksum ^= b
    print(f"  新数据校验码: 0x{new_checksum:02X}")

# 方法6: 累加和取反
checksum6 = (~sum(old_data)) & 0xFF
print(f"方法6 - 累加和取反: 0x{checksum6:02X} ({checksum6})")
if checksum6 == correct_checksum:
    print("  ✓ 匹配!")
    new_checksum = (~sum(new_data)) & 0xFF
    print(f"  新数据校验码: 0x{new_checksum:02X}")

# 方法7: 从第二个68开始到数据结束（不包括前导FE和第一个68）
# 按DLT645协议标准，应该从第一个地址字节开始
checksum7 = sum(old_data[5:]) % 256  # 从第一个地址字节11开始
print(f"方法7 - 从地址开始累加模256: 0x{checksum7:02X} ({checksum7})")
if checksum7 == correct_checksum:
    print("  ✓ 匹配!")
    new_checksum = sum(new_data[5:]) % 256
    print(f"  新数据校验码: 0x{new_checksum:02X}")

print(f"\n已知正确校验码: 0x{correct_checksum:02X}")
print("\n=== 详细数据对比 ===")
print(f"旧数据累加和: {sum(old_data)} (0x{sum(old_data):X})")
print(f"新数据累加和: {sum(new_data)} (0x{sum(new_data):X})")
print(f"差值: {sum(new_data) - sum(old_data)}")


