"""执行实际 Boot 存储代码，检查请求清除、有限重试、读回和中断恢复。"""
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
source = (root / 'bootloader/ota_storage.c').read_text(encoding='utf-8')
source = re.sub(r'^#include[^\n]*\n', '', source, flags=re.M)
source = source.replace('return *((unsigned char code *)address);', 'return memory[address];')
source = source.replace('IAP_PR = 0xACU;', 'IAP_PR = unlock_ok;')
source = source.replace('IAP_PR = 0x53U;', 'IAP_PR = lock_ok ? 0U : 1U;')
source = source.replace('IAP_C1 = 0x34U;', 'IAP_C1 = 0x34U; program_byte();')
program = (root / 'tests/game_3_2/register_model.h').read_text(encoding='utf-8') + r'''
#include "ota_protocol.h"
#include "ota_request.h"
static unsigned char memory[65536], unlock_ok = 1U, lock_ok = 1U;
static unsigned int attempts, success_on = 1U;
/**
 * 功能：模拟 IAP 写入并核对仅在关闭中断时清除 0x8205。
 * 参数：无。
 * 返回值：无。
 */
static void program_byte(void)
{
    assert(!GIE && IAP_AS == 0x5AU && IAP_AH == 0x82U && IAP_AL == 5U);
    assert(IAP_D == 0U && IAP_C0 == 1U && IAP_C1 == 0x34U);
    ++attempts;
    if (success_on != 0U && attempts >= success_on)
    {
        memory[0x8205U] = IAP_D;
    }
}
''' + source + r'''
/**
 * 功能：验证成功、已清除、重试及解锁和锁定失败的清除结果。
 * 参数：无。
 * 返回值：检查通过返回零。
 */
int main(void)
{
    unsigned char interrupt_state;
    unsigned int address;
    memset(memory, 0xA6, sizeof(memory));
    for (interrupt_state = 0U; interrupt_state < 2U; ++interrupt_state)
    {
        GIE = interrupt_state;
        memory[0x8205U] = 0xC1U;
        attempts = 0U;
        success_on = 1U;
        assert(Ota_HwClearRequest() == 1U);
        assert(memory[0x8205U] == 0U && attempts == 1U && GIE == interrupt_state);
        assert(Ota_HwClearRequest() == 1U && attempts == 1U && GIE == interrupt_state);
        memory[0x8205U] = 0xC1U;
        attempts = 0U;
        success_on = 0U;
        assert(Ota_HwClearRequest() == 0U);
        assert(memory[0x8205U] == 0xC1U && attempts == 3U && GIE == interrupt_state);
        attempts = 0U;
        success_on = 3U;
        assert(Ota_HwClearRequest() == 1U && attempts == 3U && GIE == interrupt_state);
    }
    memory[0x8205U] = 0xC1U;
    attempts = 0U;
    GIE = 1U;
    unlock_ok = 0U;
    assert(Ota_HwClearRequest() == 0U && attempts == 0U && GIE);
    unlock_ok = 1U;
    lock_ok = 0U;
    success_on = 1U;
    assert(Ota_HwClearRequest() == 0U && attempts == 1U && GIE);
    for (address = 0x8200U; address < 0x8280U; ++address)
    {
        assert(memory[address] == (address == 0x8205U ? 0U : 0xA6U));
    }
    puts("Boot 请求清除地址、有限重试、读回校验、相邻 EEPROM 和中断恢复检查通过。");
    return 0;
}
'''

with tempfile.TemporaryDirectory(prefix='ota_clear_', dir=root / 'tmp') as directory:
    output = Path(directory) / 'clear.c'
    executable = Path(directory) / 'clear.exe'
    output.write_text(program, encoding='utf-8')
    subprocess.run(['C:/msys64/mingw32/bin/gcc.exe', '-std=c99', '-Wall', '-Wextra', '-Werror',
                    '-finput-charset=UTF-8', '-I' + str(root / '2_CMSIS'),
                    '-I' + str(root / 'bootloader'), str(output), '-o', str(executable)], check=True)
    subprocess.run([str(executable)], check=True, timeout=10)
