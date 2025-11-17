import re

def extract_sync_cycles(filepath, word):
    """提取文件中的第一个和最后一个 SYNC"""
    sync_cycles = []
    
    with open(filepath, 'r', encoding='utf-8') as f:
        content = f.read()
        # 使用正则表达式匹配 SYNC 后面的数字
        matches = re.findall(rf'{word}[:\s]+(\d+)', content, re.IGNORECASE)
        sync_cycles = [int(match) for match in matches]
    
    if sync_cycles:
        first_cycle = sync_cycles[0]
        last_cycle = sync_cycles[-1]
        # print(f"第一个 {word}: {first_cycle}")
        # print(f"最后一个 {word}: {last_cycle}")
        return first_cycle, last_cycle
    else:
        print("未找到 SYNC")
        return None, None

# 使用示例
first, last = extract_sync_cycles('./build/proc_r1_p1_t4/dram.1.2.log','SYNC')
dram_cycle = last - first
first, last = extract_sync_cycles('./build/proc_r1_p1_t0/sniper.0.1.log','CYCLE')
total_cycle = last
print(f'memory access Cycle: {dram_cycle}, Total Cycle: {total_cycle}, Proportion: {dram_cycle/total_cycle}')

with open('./transformer_memory_access_latency_proportion.txt','w') as f:
    f.write(f'memory access Cycle: {dram_cycle}, Total Cycle: {total_cycle}, Proportion: {dram_cycle/total_cycle}\n')