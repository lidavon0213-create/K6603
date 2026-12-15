"""执行实际串口中断、请求解析、EEPROM 写入与主循环看门狗复位路径。"""
from pathlib import Path
import re
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]


def block(text, opening):
    """功能：提取成对花括号包裹的代码。
    参数：text 为源码，opening 为左花括号位置。
    返回值：包含左右花括号的代码块。
    """
    depth = 1
    end = opening + 1
    while depth:
        depth += (text[end] == '{') - (text[end] == '}')
        end += 1
    return text[opening:end]


app = (root / '1_demo/Project/src/Rx_Choose.c').read_text(encoding='utf-8')
app = re.sub(r'^#include[^\n]*\n', '', app, flags=re.M)
app = app.replace('IAP_C1 = 0x34U;', 'IAP_C1 = 0x34U; program_byte();')
app, replacements = re.subn(r'for\s*\(\s*;\s*;\s*\)\s*\{[^{}]*\}',
                            'simulate_watchdog_reset();', app)
assert replacements == 1, '统一命令处理函数中未找到唯一的看门狗复位路径'
interrupt = (root / '1_demo/Project/src/int.c').read_text(encoding='utf-8')
interrupt = interrupt[interrupt.index('void INT5Interrupt()'):]
interrupt = 'void INT5Interrupt(void)\n' + block(interrupt, interrupt.index('{'))
main = (root / '1_demo/Project/src/main.c').read_text(encoding='utf-8')
loop_start = main.index('{', main.index('while (1)'))
loop = block(main, loop_start)
assert 'App_UpgradeProcess' not in loop, '主循环不应再独立处理升级请求'

program = (root / 'tests/game_3_2/register_model.h').read_text(encoding='utf-8') + r'''
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <setjmp.h>
#include "ota_request.h"
static unsigned char eeprom[128], unlock_ok = 1U, lock_ok = 1U;
static unsigned char rx_byte;
static volatile unsigned char Rx_data_buff[5], Rx_cnt;
static unsigned char Rx_flag, conmonct_frist, wait_light_type, mode;
static unsigned int attempts, success_on = 1U, unlocks, locks, resets;
static jmp_buf reset_done;
#undef CLR_WDT
#define CLR_WDT ((void)0)
#define Headle_Value 0x55U
#define End_Value 0xAAU
#define u8 unsigned char
#define bit unsigned char
static unsigned char tx_count, expected_gie;
/**
 * 功能：记录查询回复字节数并确认发送前已恢复原中断状态。
 * 参数：value 为发送的字节。
 * 返回值：无。
 */
void UART0_TX_DAT(unsigned char value)
{
    (void)value;
    assert(GIE == expected_gie && tx_count < 25U);
    ++tx_count;
}
/**
 * 功能：模拟 SDK 的 IAP 解锁接口。
 * 参数：无。
 * 返回值：场景指定的解锁结果。
 */
unsigned char IAP_UNLOCK(void)
{
    assert(!GIE);
    ++unlocks;
    return unlock_ok;
}
/**
 * 功能：模拟 SDK 的 IAP 锁定接口。
 * 参数：无。
 * 返回值：场景指定的锁定结果。
 */
unsigned char IAP_LOCK(void)
{
    assert(!GIE);
    ++locks;
    return lock_ok;
}
/**
 * 功能：模拟 SDK 的 EEPROM 读取接口。
 * 参数：address 为读取地址。
 * 返回值：模拟 EEPROM 字节。
 */
unsigned char IAP_DATA_RD(unsigned int address)
{
    assert(address == OTA_REQUEST_ADDRESS);
    return eeprom[5];
}
/**
 * 功能：模拟 IAP 编程触发并检查目标地址、中断状态和数据。
 * 参数：无。
 * 返回值：无。
 */
static void program_byte(void)
{
    assert(!GIE && IAP_AS == 0x5AU && IAP_AL == 5U && IAP_AH == 0x82U);
    assert(IAP_D == 0xC1U && IAP_C0 == 1U && IAP_C1 == 0x34U);
    ++attempts;
    if (success_on != 0U && attempts >= success_on)
    {
        eeprom[5] = IAP_D;
    }
}
/**
 * 功能：向实际接收中断提供当前字节。
 * 参数：无。
 * 返回值：当前接收字节。
 */
unsigned char UART0_RX8_DAT(void)
{
    return rx_byte;
}
/**
 * 功能：提供业务灯关闭替身。
 * 参数：无。
 * 返回值：无。
 */
void conmonct_wait_light_disable(void)
{
}
/**
 * 功能：提供业务模式切换替身。
 * 参数：无。
 * 返回值：无。
 */
void choose_mode_value(void)
{
}
/**
 * 功能：提供按键上报替身。
 * 参数：无。
 * 返回值：无。
 */
void key_control_choose(void)
{
}
/**
 * 功能：提供等待灯替身。
 * 参数：value 为灯参数。
 * 返回值：无。
 */
void conmonct_wait_light_enable(unsigned char value)
{
    (void)value;
}
/**
 * 功能：验证停止喂狗前的标记和硬件设置，再模拟看门狗复位。
 * 参数：无。
 * 返回值：不返回。
 */
static void simulate_watchdog_reset(void)
{
    assert(!GIE && WDT_C == 3U && eeprom[5] == 0xC1U);
    ++resets;
    longjmp(reset_done, 1);
}
''' + app + interrupt + '''
/**
 * 功能：执行当前应用的一个实际主循环周期。
 * 参数：无。
 * 返回值：无。
 */
static void app_iteration(void)
''' + loop + r'''
/**
 * 功能：通过实际串口中断逐字节送入数据。
 * 参数：bytes 为数据，count 为字节数。
 * 返回值：无。
 */
static void feed(const unsigned char *bytes, unsigned char count)
{
    unsigned char index;
    for (index = 0U; index < count; ++index)
    {
        rx_byte = bytes[index];
        RX0_IF = 1U;
        INT5Interrupt();
        assert(!RX0_IF);
    }
}
/**
 * 功能：检查错误帧、写入重试、中断恢复和 PS3 闪灯状态下的复位。
 * 参数：无。
 * 返回值：检查通过返回零。
 */
int main(void)
{
    static const unsigned char command[] = {0x55,0xC1,1,1,0xAA};
    static const unsigned char normal[] = {0x55,0x12,1,1,0xAA};
    static const unsigned char query[] =
    {
        0x55U, 0xC6U, 0x00U, 0x00U, 0xAAU
    };
    unsigned char changed[5];
    unsigned char zero = 0U;
    unsigned int position, value, index;
    unsigned char interrupt_state, mode_state;
    memset(eeprom, 0xA6, sizeof(eeprom));
    eeprom[5] = 0xFFU;
    /* 改动任意一个字节后都不应产生 C6 回复。 */
    for (position = 0U; position < 5U; ++position)
    {
        for (value = 0U; value < 256U; ++value)
        {
            if (value == query[position])
            {
                continue;
            }
            memcpy(changed, query, 5U);
            changed[position] = (unsigned char)value;
            feed(changed, 5U);
            app_iteration();
            assert(!tx_count && !attempts && !resets);
        }
    }
    for (interrupt_state = 0U; interrupt_state < 2U; ++interrupt_state)
    {
        expected_gie = interrupt_state;
        GIE = interrupt_state;
        feed(query, 4U);
        app_iteration();
        assert(!tx_count);
        feed(query + 4U, 1U);
        app_iteration();
        assert(tx_count == 25U && GIE == interrupt_state);
        assert(!attempts && !resets && !unlocks && eeprom[5] == 0xFFU);
        tx_count = 0U;
    }
    puts("C6 查询的错误帧、残帧、原中断状态和升级标记隔离检查通过。");
    for (position = 0U; position < 5U; ++position)
    {
        for (value = 0U; value < 256U; ++value)
        {
            if (value == command[position])
            {
                continue;
            }
            memcpy(changed, command, 5U);
            changed[position] = (unsigned char)value;
            feed(&zero, 1U);
            feed(changed, 5U);
            app_iteration();
            assert(attempts == 0U && resets == 0U && WDT_C == 0U);
        }
    }
    feed(&zero, 1U);
    feed(normal, 5U);
    assert(Rx_data_buff[4] == 0xAAU);
    feed(command, 4U);
    app_iteration();
    assert(attempts == 0U);
    feed(command + 4U, 1U);
    assert(attempts == 0U);
    success_on = 0U;
    GIE = 1U;
    app_iteration();
    assert(attempts == 3U && !resets && GIE && WDT_C == 0U);
    for (interrupt_state = 0U; interrupt_state < 2U; ++interrupt_state)
    {
        attempts = 0U;
        success_on = 3U;
        eeprom[5] = 0xFFU;
        GIE = interrupt_state;
        assert(App_UpgradeWriteMarker() == 1U);
        assert(attempts == 3U && GIE == interrupt_state);
        assert(App_UpgradeWriteMarker() == 1U && attempts == 3U);
    }
    eeprom[5] = 0xFFU;
    attempts = 0U;
    unlock_ok = 0U;
    GIE = 1U;
    assert(App_UpgradeWriteMarker() == 0U && attempts == 0U && GIE);
    unlock_ok = 1U;
    lock_ok = 0U;
    success_on = 1U;
    assert(App_UpgradeWriteMarker() == 0U && attempts == 1U && GIE);
    lock_ok = 1U;
    for (interrupt_state = 0U; interrupt_state < 2U; ++interrupt_state)
    {
        GIE = interrupt_state;
        Rx_data_buff[4] = 0U;
        Reason_Rx_Data_Choose_Funtion();
        assert(GIE == interrupt_state);
        feed(normal, 5U);
        Reason_Rx_Data_Choose_Funtion();
        assert(GIE == interrupt_state && mode == 1U && Rx_flag == 2U);
        success_on = 0U;
        eeprom[5] = 0xFFU;
        attempts = 0U;
        feed(command, 5U);
        Reason_Rx_Data_Choose_Funtion();
        assert(GIE == interrupt_state && attempts == 3U && WDT_C == 0U);
    }
    success_on = 1U;
    for (mode_state = 0U; mode_state < 2U; ++mode_state)
    {
        eeprom[5] = 0xFFU;
        attempts = resets = WDT_C = 0U;
        GIE = 1U;
        mode = 0x55U;
        Rx_flag = 0U;
        feed(normal, 5U);
        app_iteration();
        assert(mode == 1U && Rx_flag == 2U);
        if (mode_state != 0U)
        {
            static const unsigned char flash_command[] =
            {
                0x55U, 0xDDU, 1U, 0U, 0xAAU
            };
            feed(flash_command, 5U);
            app_iteration();
            assert(mode == 5U && Rx_flag == 1U && (TMR3_C0 & 0x80U));
        }
        feed(command, 5U);
        assert(!attempts);
        if (setjmp(reset_done) == 0)
        {
            app_iteration();
            assert(0);
        }
        assert(resets == 1U && attempts == 1U);
    }
    for (index = 0U; index < sizeof(eeprom); ++index)
    {
        assert(eeprom[index] == (index == 5U ? 0xC1U : 0xA6U));
    }
    assert(unlocks && locks);
    puts("统一命令处理：完整帧、错误帧、旧帧尾隔离、中断恢复及普通和闪灯状态下看门狗复位检查通过。");
    return 0;
}
'''

with tempfile.TemporaryDirectory(prefix='app_upgrade_', dir=root / 'tmp') as directory:
    output = Path(directory) / 'app.c'
    executable = Path(directory) / 'app.exe'
    output.write_text(program, encoding='utf-8')
    subprocess.run(['C:/msys64/mingw32/bin/gcc.exe', '-std=c99', '-Wall', '-Wextra', '-Werror',
                    '-finput-charset=UTF-8', '-I' + str(root / '2_CMSIS'),
                    str(output), '-o', str(executable)], check=True)
    subprocess.run([str(executable)], check=True, timeout=10)
