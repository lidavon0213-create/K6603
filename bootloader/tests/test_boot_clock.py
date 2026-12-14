"""执行 Boot 初始化与跳转，检查时钟、串口及按键和灯脚不被配置。"""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[2]
source = (root / 'bootloader/boot_main.c').read_text(encoding='utf-8')
main = source[source.index('void main(void)'):]
initialization = main[main.index('    GIE_DIS;'):main.index('    Ota_Init();')]
jump = source[source.index('static void jump_application(void)'):source.index('void main(void)')]
jump = jump.replace('((void(code *)(void))0x0800U)();', 'application_entered = 1U;')
model = (root / 'tests/game_3_2/register_model.h').read_text(encoding='utf-8')
program = model + r"""
#undef CLK_SHIFT_D
#define CLK_SHIFT_D (test_regs[0xff].byte)
static unsigned char Boot_RxHead, Boot_RxTail, Boot_RxFault;
static unsigned char application_entered;
""" + jump + r"""
/**
 * 功能：执行当前 Boot 的初始化代码。
 * 参数：无。
 * 返回值：无。
 */
static void configure_boot(void)
{
""" + initialization + r"""
}
/**
 * 功能：验证时钟、串口、非串口引脚和应用跳转。
 * 参数：无。
 * 返回值：检查通过返回零。
 */
int main(void)
{
    unsigned long system_hz;
    unsigned long baud;
    P1_FUNC2 = 0xA5U;
    P2_FUNC0 = 0x5AU;
    P1_ODE = P1_PUE = P1_PDE = 0x30U;
    P2_ODE = P2_PUE = P2_PDE = 1U;
    configure_boot();
    system_hz = 16000000UL >> (CLK_C0 & 0x0fU);
    assert(system_hz == 8000000UL);
    baud = system_hz / ((((unsigned int)UART0_BRH << 8) | UART0_BRL) + 1U);
    assert(baud >= 111744UL && baud <= 118656UL);
    assert(UART0_TXC == 0x02U && UART0_RXC == 0x01U);
    assert(P1_FUNC1 == 0x22U && P0_FUNC0 == 0U);
    assert(UART0_BRL == 69U && UART0_BRH == 0U);
    assert((P1_OE & 0x0cU) == 4U && (P1_IE & 0x0cU) == 8U);
    assert((P1_PUE & 0x0cU) == 8U && (P1_PDE & 0x0cU) == 0U);
    assert((TMR2_C0 & 0x7fU) == 0x20U && TMR2_CY == 0U);
    assert(WDT_C == 0x10U);
    assert(P1_FUNC2 == 0xA5U && P2_FUNC0 == 0x5AU);
    assert((P1_OE & 0x30U) == 0U && (P1_IE & 0x30U) == 0U);
    assert((P2_OE & 1U) == 0U && (P2_IE & 1U) == 0U);
    assert((P1_ODE & 0x30U) == 0x30U);
    assert((P1_PUE & 0x30U) == 0x30U && (P1_PDE & 0x30U) == 0x30U);
    assert((P2_ODE & 1U) == 1U && (P2_PUE & 1U) == 1U && (P2_PDE & 1U) == 1U);
    jump_application();
    assert(application_entered == 1U);
    assert(P1_FUNC1 == 0U && (P1_OE & 0x0cU) == 0U);
    assert(UART0_RXC == 0U && UART0_TXC == 0U);
    assert((TMR2_C0 & 0x80U) == 0U);
    puts("Boot 时钟、串口、按键及灯脚保持原状、应用跳转检查通过。");
    return 0;
}
"""

with tempfile.TemporaryDirectory(prefix='f06_boot_clock_', dir=root / 'tmp') as directory:
    test_source = Path(directory) / 'clock.c'
    executable = Path(directory) / 'clock.exe'
    test_source.write_text(program, encoding='utf-8')
    subprocess.run(['C:/msys64/mingw32/bin/gcc.exe', '-std=c99', '-Wall', '-Wextra', '-Werror',
                    '-finput-charset=UTF-8', '-I', str(root / '2_CMSIS'),
                    str(test_source), '-o', str(executable)], check=True)
    subprocess.run([str(executable)], check=True, timeout=10)
