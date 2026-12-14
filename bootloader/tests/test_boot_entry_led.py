"""执行当前 Boot 主循环，验证软件入口、六秒超时、升级完成清标记及无灯效。"""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
source = (root / 'bootloader/boot_main.c').read_text(encoding='utf-8')
source = source.replace('#include "Inc_mcu.h"', '')
source = source.replace('((void(code *)(void))0x0800U)();', 'jumped = 1; longjmp(done, 1);')
source = source.replace('void main(void)', 'static void run_boot(void)')
source = source.replace('    for (;;)', '    running = 1;\n    for (steps = 0; steps < 700; ++steps)')
source = source.replace('UART0_TXB = value;', '''UART0_TXB = value;
    if (sent_count % 5U == 4U && sent[sent_count - 2U] == 0xC5U && value == 1U)
    {
        assert(request == 0U);
    }
    sent[sent_count++] = value;''')
model = (root / 'tests/game_3_2/register_model.h').read_text(encoding='utf-8')
prefix = model + r"""
#include <setjmp.h>
#include "ota_protocol.h"
#define data
#define xdata
#undef CLK_SHIFT_D
#define CLK_SHIFT_D (test_regs[0xff].byte)
static jmp_buf done;
static unsigned char send_c3, running, jumped, original_p14;
static unsigned char request, record, clear_ok, save_ok;
static unsigned int record_length;
static unsigned char record_sum[2], flash_area[6144];
static unsigned int steps, sent_count, clear_calls;
static unsigned char sent[256];
static void tick(void);
#undef CLR_WDT
#define CLR_WDT tick()
"""
suffix = r"""
static const unsigned char c3[] = {0x55,0x55,0xC3,0x8A,1,0,3,0,0,0,0x8C,0,0,0x90};
static const unsigned char c4[] = {0x55,0x55,0xC4,0x87,0,0,2,0x34,0x56,0,0x8C};
static const unsigned char c5[] = {0x55,0x55,0xC5,0x80};
/**
 * 功能：推进节拍并按场景注入完整、错误或残缺 C3。
 * 参数：无。
 * 返回值：无。
 */
static void tick(void)
{
    unsigned int begin_tick = send_c3 == 7U ? 586U : (send_c3 == 8U ? 587U : 100U);
    if (!running)
    {
        return;
    }
    assert(P14 == original_p14 && P15 == 1U && P20 == 1U);
    assert(P1_FUNC2 == 0xA5U && P2_FUNC0 == 0x5AU);
    assert((P1_OE & 0x30U) == 0U && (P2_OE & 1U) == 0U);
    assert((P1_IE & 0x30U) == 0U && (P2_IE & 1U) == 0U);
    assert((P1_PUE & 0x30U) == 0x30U && (P1_PDE & 0x30U) == 0x30U);
    TMR2_IF = 1U;
    if (send_c3 && send_c3 != 4U && steps >= begin_tick && steps < begin_tick + sizeof(c3))
    {
        unsigned char value = c3[steps - begin_tick];
        if (send_c3 == 2U && steps == begin_tick + 13U)
        {
            value = 3U;
        }
        if (send_c3 == 3U && steps >= begin_tick + 10U)
        {
            return;
        }
        Boot_RxBuffer[Boot_RxHead++] = value;
    }
    if (send_c3 == 4U)
    {
        Boot_RxBuffer[Boot_RxHead++] = 0x55U;
    }
    if (send_c3 == 5U || send_c3 == 9U)
    {
        if (steps >= 150U && steps < 150U + sizeof(c4))
        {
            Boot_RxBuffer[Boot_RxHead++] = c4[steps - 150U];
        }
        if (steps >= 200U && steps < 200U + sizeof(c5))
        {
            Boot_RxBuffer[Boot_RxHead++] = c5[steps - 200U];
        }
        if (send_c3 == 9U && steps >= 300U && steps < 300U + sizeof(c5))
        {
            clear_ok = 1U;
            Boot_RxBuffer[Boot_RxHead++] = c5[steps - 300U];
        }
    }
}
/**
 * 功能：模拟出厂空记录和应用入口。
 * 参数：address 为读取地址。
 * 返回值：对应的模拟存储字节。
 */
unsigned char Ota_HwRead(unsigned int address)
{
    if (address == 0x8205U)
    {
        return request;
    }
    if (address == 0x8200U)
    {
        return record;
    }
    assert(address >= 0x0800U && address < 0x2000U);
    return flash_area[address - 0x0800U];
}
/**
 * 功能：模拟不存在可用镜像记录。
 * 参数：s、length、sum 为记录输出指针。
 * 返回值：零。
 */
unsigned char Ota_HwLoad(unsigned char *s, unsigned int *length, unsigned char *sum)
{
    if (record != 0x5BU && record != 0xA6U)
    {
        return 0U;
    }
    *s = record == 0xA6U ? OTA_STATE_VALID : OTA_STATE_UPDATING;
    *length = record_length;
    memcpy(sum, record_sum, 2U);
    return 1U;
}
/**
 * 功能：模拟镜像记录写入成功。
 * 参数：s、length、sum 为记录内容。
 * 返回值：一。
 */
unsigned char Ota_HwSave(unsigned char s, unsigned int length, const unsigned char *sum)
{
    if (!save_ok)
    {
        return 0U;
    }
    record = s == OTA_STATE_VALID ? 0xA6U : 0x5BU;
    record_length = length;
    memcpy(record_sum, sum, 2U);
    return 1U;
}
/**
 * 功能：模拟应用 Flash 字节写入成功。
 * 参数：address 为地址，value 为写入值。
 * 返回值：一。
 */
unsigned char Ota_HwWrite(unsigned int address, unsigned char value)
{
    assert(address >= 0x0800U && address < 0x2000U);
    flash_area[address - 0x0800U] = value;
    return 1U;
}
/**
 * 功能：模拟请求清除，并检查升级提交先于清除动作。
 * 参数：无。
 * 返回值：按场景返回清除成功或失败。
 */
unsigned char Ota_HwClearRequest(void)
{
    ++clear_calls;
    if (Ota_HandshakeSeen())
    {
        assert(record == 0xA6U);
    }
    if (clear_ok)
    {
        request = 0U;
    }
    return clear_ok;
}
/**
 * 功能：执行指定按键组合、应用状态和 C3 场景。
 * 参数：pins 为按键组合，valid 为应用有效性，kind 为 C3 场景。
 * 返回值：无。
 */
static void scenario(unsigned char pins, unsigned char valid, unsigned char kind,
                     unsigned char marker, unsigned char clear)
{
    P05 = pins & 1U;
    P10 = (pins >> 1) & 1U;
    P14 = original_p14 = (pins >> 2) & 1U;
    memset(flash_area, 0xFF, sizeof(flash_area));
    flash_area[0] = valid ? 2U : 0xFFU;
    request = marker;
    record = 0xFFU;
    record_length = 0U;
    clear_ok = clear;
    save_ok = kind != 6U;
    send_c3 = kind;
    P1_FUNC2 = 0xA5U;
    P2_FUNC0 = 0x5AU;
    P1_ODE = P1_PUE = P1_PDE = 0x30U;
    P2_ODE = P2_PUE = P2_PDE = 1U;
    P15 = P20 = 1U;
    P1_OE = P1_IE = P2_OE = P2_IE = 0U;
    running = jumped = 0U;
    steps = sent_count = clear_calls = 0U;
    if (setjmp(done) == 0)
    {
        run_boot();
    }
}
/**
 * 功能：验证软件入口、六秒边界、合法握手及完成后清除请求。
 * 参数：无。
 * 返回值：检查通过返回零。
 */
int main(void)
{
    unsigned char pins;
    unsigned char kind;
    unsigned int index;
    unsigned int marker;
    unsigned int c5_successes;
    unsigned int c5_failures;
    for (marker = 0U; marker < 256U; ++marker)
    {
        scenario(0U, 1U, 0U, (unsigned char)marker, 1U);
        assert(jumped);
        assert(steps == (marker == 0xC1U ? 599U : 0U));
        assert(clear_calls == (marker == 0xC1U ? 1U : 0U));
        if (marker == 0xC1U)
        {
            assert(request == 0U);
        }
    }
    for (pins = 0U; pins < 8U; ++pins)
    {
        scenario(pins, 1U, 0U, 0U, 1U);
        assert(jumped && steps == 0U && sent_count == 0U);
        for (kind = 0U; kind < 5U; ++kind)
        {
            scenario(pins, 1U, kind, 0xC1U, 1U);
            if (kind == 1U)
            {
                assert(!jumped && steps == 700U && Ota_HandshakeSeen());
            }
            else
            {
                assert(jumped && steps == 599U && request == 0U);
            }
        }
    }
    scenario(0U, 0U, 0U, 0U, 1U);
    assert(!jumped && steps == 700U && clear_calls == 0U);
    scenario(0U, 1U, 0U, 0xC1U, 0U);
    assert(!jumped && steps == 700U && clear_calls == 1U && request == 0xC1U);
    scenario(0U, 1U, 6U, 0xC1U, 1U);
    assert(!jumped && steps == 700U && Ota_HandshakeSeen());
    scenario(0U, 1U, 7U, 0xC1U, 1U);
    assert(!jumped && steps == 700U && Ota_HandshakeSeen());
    scenario(0U, 1U, 8U, 0xC1U, 1U);
    assert(jumped && steps == 599U && !Ota_HandshakeSeen());
    for (kind = 5U; kind <= 9U; kind += 4U)
    {
        scenario(0U, 1U, kind, 0xC1U, kind == 5U);
        assert(!jumped && steps == 700U && Ota_AppValid() && request == 0U);
        c5_successes = c5_failures = 0U;
        for (index = 0U; index < sent_count; index += 5U)
        {
            if (sent[index + 2U] == 0xC5U)
            {
                c5_successes += sent[index + 4U] == 1U;
                c5_failures += sent[index + 4U] == 0U;
            }
        }
        assert(c5_successes == 1U && c5_failures == (kind == 9U ? 1U : 0U));
        running = jumped = 0U;
        steps = sent_count = 0U;
        if (setjmp(done) == 0)
        {
            run_boot();
        }
        assert(jumped && steps == 0U && sent_count == 0U);
    }
    puts("Boot 软件入口、六秒超时边界、合法 C3、C5 清标记及下次上电直跳检查通过。");
    return 0;
}
"""

with tempfile.TemporaryDirectory(prefix='f06_boot_entry_', dir=root / 'tmp') as directory:
    path = Path(directory) / 'entry.c'
    exe = Path(directory) / 'entry.exe'
    path.write_text(prefix + source + suffix, encoding='utf-8')
    subprocess.run(['C:/msys64/mingw32/bin/gcc.exe', '-std=c99', '-Wall', '-Wextra', '-Werror',
                    '-finput-charset=UTF-8', '-I' + str(root / 'bootloader'),
                    '-I' + str(root / '2_CMSIS'), str(path),
                    str(root / 'bootloader/ota_protocol.c'), '-o', str(exe)], check=True)
    subprocess.run([str(exe)], check=True, timeout=10)
