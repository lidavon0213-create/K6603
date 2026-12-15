"""执行当前应用初始化、实际收帧与灯效，验证串口进入闪灯及后续命令切换。"""
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def extract(source, name):
    """功能：提取当前源码中的完整函数。
    参数：source 为源码，name 为函数名。
    返回值：包含函数声明和函数体的代码。
    """
    match = re.search(r"(?:static\s+)?void\s+" + name + r"\s*\([^)]*\)(?:\s+interrupt\s+\d+)?\s*(?://[^\n]*\n\s*)?\{", source)
    if not match:
        raise AssertionError("未找到函数：" + name)
    opening = source.index("{", match.start())
    position = opening + 1
    depth = 1
    while depth:
        depth += (source[position] == "{") - (source[position] == "}")
        position += 1
    return re.sub(r"\s+interrupt\s+\d+", "", source[match.start():position])


main_source = (ROOT / "1_demo/Project/src/main.c").read_text(encoding="utf-8-sig")
handler_source = (ROOT / "1_demo/Project/src/Rx_Choose.c").read_text(encoding="utf-8-sig")
light_source = (ROOT / "1_demo/Project/src/conmonct_light.c").read_text(encoding="utf-8-sig")
init_source = (ROOT / "1_demo/Project/src/Init.c").read_text(encoding="utf-8-sig")
key_source = (ROOT / "1_demo/Project/src/key.c").read_text(encoding="utf-8-sig")
interrupt_source = (ROOT / "1_demo/Project/src/int.c").read_text(encoding="utf-8-sig")
assert "check_power_on_mode" not in main_source, "上电 MODE 检测尚未移除"
assert "power_on_mode_flag" not in main_source + handler_source, "上电模式锁存尚未移除"
main_function = extract(main_source, "main")
initialization = main_function[main_function.index("Rx_flag = 0;"):main_function.index("while (1)")]
loop = main_function[main_function.index("{", main_function.index("while (1)")):]
loop = loop[:loop.rfind("}")]

program = (ROOT / "tests/game_3_2/register_model.h").read_text(encoding="utf-8") + r'''
typedef unsigned char u8;
typedef unsigned int u16;
#define xdata
#undef CLK_SHIFT_D
#define CLK_SHIFT_D (test_regs[0xff].byte)
#define Headle_Value 0x55U
#define End_Value 0xAAU
#define delay_1ms(milliseconds) ((void)(milliseconds))
#define choose_first_data() ((void)0)
#define choose_mode_value() ((void)0)
#define check_direction_mode() ((void)0)
#define check_function_shoulder() ((void)0)
#define key_Joystick_choose() ((void)0)
#define clear_key() ((void)0)
#define choose_mode(selected_mode, buffer) ((void)(selected_mode), (void)(buffer), ++reports)
static u8 light_mux_mode, tm1_cnt, conmonct_frist, wait_light_type, tm1_max_cnt, Rx_flag, mode, rx_byte;
static unsigned int reports;
static volatile u8 Rx_data_buff[5], Rx_cnt;
static u8 reply_count;
/**
 * 功能：逐字节检查在线应答内容，确认取帧及恢复中断均在发送之前完成。
 * 参数：value 为应用发送的字节。
 * 返回值：无。
 */
void UART0_TX_DAT(u8 value)
{
    static const u8 reply[] =
    {
        0x55U, 0xC6U, 0x01U, 0x01U, 0xAAU
    };
    assert(GIE && Rx_data_buff[4] == 0U);
    assert(reply_count < 25U && value == reply[reply_count % 5U]);
    ++reply_count;
}
/**
 * 功能：模拟 SDK 串口分频写入。
 * 参数：value 为分频值。
 * 返回值：无。
 */
void UART0_BRR_WR(unsigned int value)
{
    UART0_BRL = (unsigned char)value;
    UART0_BRH = (unsigned char)(value >> 8);
}
/**
 * 功能：向实际串口中断提供当前字节。
 * 参数：无。
 * 返回值：当前接收字节。
 */
unsigned char UART0_RX8_DAT(void)
{
    return rx_byte;
}
/**
 * 功能：为灯效检查提供升级写入失败的替身。
 * 参数：无。
 * 返回值：零。
 */
static unsigned char App_UpgradeWriteMarker(void)
{
    return 0U;
}
'''
for name in ["system_init", "PORT_Init", "UART_Init", "ADC_Init", "tim1_init", "tim2_init", "tim3_init", "control_light"]:
    program += extract(init_source, name) + "\n"
for name in ["key_init", "key_control_choose"]:
    program += extract(key_source, name) + "\n"
for name in ["conmonct_wait_light_enable", "conmonct_wait_light_disable"]:
    program += extract(light_source, name) + "\n"
for name in ["INT5Interrupt", "INT1Interrupt", "INT2Interrupt"]:
    program += extract(interrupt_source, name) + "\n"
program += extract(handler_source, "Reason_Rx_Data_Choose_Funtion") + "\n"
program += r'''
/**
 * 功能：执行实际应用初始化顺序。
 * 参数：无。
 * 返回值：无。
 */
static void configure_application(void)
{
''' + initialization + r'''
}
/**
 * 功能：执行实际应用的一个主循环周期。
 * 参数：无。
 * 返回值：无。
 */
static void one_iteration(void)
''' + loop + r'''
/**
 * 功能：模拟复位并执行当前应用初始化。
 * 参数：pressed 表示上电时 MODE 是否按下。
 * 返回值：无。
 */
static void reset_application(unsigned char pressed)
{
    unsigned int index;
    memset(test_regs, 0, sizeof(test_regs));
    tm1_cnt = light_mux_mode = conmonct_frist = Rx_flag = rx_byte = Rx_cnt = 0U;
    mode = 1U;
    wait_light_type = 1U;
    tm1_max_cnt = 50U;
    reports = 0U;
    for (index = 0U; index < 5U; ++index)
    {
        Rx_data_buff[index] = 0U;
    }
    P14 = pressed ? 0U : 1U;
    configure_application();
    assert(Rx_flag == 0U && (TMR3_C0 & 0x80U) == 0U);
}
/**
 * 功能：通过实际接收中断发送五字节帧，再执行主循环处理。
 * 参数：bytes 为待发送的五字节数据。
 * 返回值：无。
 */
static void send_frame(const unsigned char *bytes)
{
    unsigned char index;
    for (index = 0U; index < 5U; ++index)
    {
        rx_byte = bytes[index];
        RX0_IF = 1U;
        INT5Interrupt();
    }
    one_iteration();
}
/**
 * 功能：验证单次查询只回复五包，保持模式、灯脚、定时器和正常上报。
 * 参数：无。
 * 返回值：无。
 */
static void check_query(void)
{
    static const u8 query[] =
    {
        0x55U, 0xC6U, 0x00U, 0x00U, 0xAAU
    };
    u8 saved_flag = Rx_flag, saved_mode = mode, saved_mux = light_mux_mode;
    u8 timer1 = TMR1_C0, timer3 = TMR3_C0, p15 = P15, p20 = P20;
    u8 oe1 = P1_OE, oe2 = P2_OE;
    unsigned int before = reports;
    assert(reply_count == 0U);
    send_frame(query);
    assert(reply_count == 25U);
    one_iteration();
    assert(reply_count == 25U && reports == before + (saved_flag ? 2U : 0U));
    assert(Rx_flag == saved_flag && mode == saved_mode && light_mux_mode == saved_mux);
    assert(TMR1_C0 == timer1 && TMR3_C0 == timer3 && P15 == p15 && P20 == p20);
    assert(P1_OE == oe1 && P2_OE == oe2);
    reply_count = 0U;
}
/**
 * 功能：确认串口闪灯启动时的标志、灯脚及定时器状态。
 * 参数：无。
 * 返回值：无。
 */
static void expect_flash(void)
{
    assert(Rx_flag == 1U && mode == 5U);
    assert((P0_OE & 0xC0U) == 0U && (P0_IE & 0xC0U) == 0xC0U);
    assert((TMR3_C0 & 0x80U) != 0U && (TMR1_C0 & 0x80U) == 0U);
    assert(!light_mux_mode && P15 == 1U && P20 == 1U);
    assert((P1_OE & 0x20U) != 0U && (P2_OE & 1U) != 0U);
}
/**
 * 功能：验证上电按键不触发、完整命令触发及后续模式包退出闪灯。
 * 参数：无。
 * 返回值：检查通过返回零。
 */
int main(void)
{
    static const unsigned char flash_command[5] =
    {
        0x55U, 0xDDU, 1U, 0U, 0xAAU
    };
    static const unsigned char commands[6] =
    {
        0x78U, 0x56U, 0x12U, 0x34U, 0x9AU, 0xCCU
    };
    static const unsigned char modes[6] =
    {
        4U, 5U, 1U, 2U, 3U, 0U
    };
    unsigned char frame[5];
    unsigned char pressed, index, position, saved_p15, saved_p20;
    unsigned int value;
    for (pressed = 0U; pressed < 2U; ++pressed)
    {
        reset_application(pressed);
        one_iteration();
        assert(Rx_flag == 0U && (TMR3_C0 & 0x80U) == 0U);
        send_frame(flash_command);
        expect_flash();
        assert(reports == 1U && Rx_data_buff[4] == 0U);
        TMR3_IF = 1U;
        INT2Interrupt();
        assert(P15 == 0U && P20 == 0U);
        one_iteration();
        assert(P15 == 0U && P20 == 0U && reports == 2U);
        TMR3_IF = 1U;
        INT2Interrupt();
        assert(P15 == 1U && P20 == 1U);
    }
    /* 交替发送两条命令，检查所有参数组合，包括原闪灯帧 55 56 01 00 AA。 */
    reset_application(0U);
    memcpy(frame, flash_command, 5U);
    for (value = 0U; value < 65536U; ++value)
    {
        frame[1] = 0xDDU;
        frame[2] = (unsigned char)(value >> 8);
        frame[3] = (unsigned char)value;
        send_frame(frame);
        expect_flash();
        frame[1] = 0x56U;
        send_frame(frame);
        assert(Rx_flag == 1U && mode == 5U);
        assert((TMR3_C0 & 0x80U) == 0U && Rx_data_buff[4] == 0U);
    }
    assert(reports == 131072U);
    for (position = 0U; position < 5U; ++position)
    {
        if (position == 2U || position == 3U)
        {
            continue;
        }
        for (value = 0U; value < 256U; ++value)
        {
            if (value == flash_command[position])
            {
                continue;
            }
            reset_application(1U);
            memcpy(frame, flash_command, 5U);
            frame[position] = (unsigned char)value;
            send_frame(frame);
            assert((TMR3_C0 & 0x80U) == 0U);
        }
    }
    for (index = 0U; index < 6U; ++index)
    {
        reset_application(0U);
        send_frame(flash_command);
        expect_flash();
        TMR3_IF = 1U;
        frame[0] = 0x55U;
        frame[1] = commands[index];
        frame[2] = frame[3] = 1U;
        frame[4] = 0xAAU;
        send_frame(frame);
        assert((TMR3_C0 & 0x80U) == 0U && TMR3_IF == 0U);
        assert(mode == modes[index]);
        if (commands[index] == 0x78U)
        {
            assert(light_mux_mode == 4U && (TMR1_C0 & 0x80U));
            assert(!(P1_OE & 0x20U) && !(P1_IE & 0x20U) && (P2_OE & 1U));
            saved_p15 = P15;
            saved_p20 = P20;
            TMR1_IF = 1U;
            INT1Interrupt();
            assert(P15 == saved_p15 && P20 != saved_p20);
        }
        check_query();
        assert(Rx_flag == (commands[index] == 0x56U ? 1U : (commands[index] == 0xCCU ? 0U : 2U)));
        saved_p15 = P15;
        saved_p20 = P20;
        INT2Interrupt();
        assert(P15 == saved_p15 && P20 == saved_p20);
        send_frame(flash_command);
        expect_flash();
    }
    reset_application(0U);
    send_frame(flash_command);
    memcpy(frame, flash_command, 5U);
    check_query();
    check_query();
    frame[1] = 0xEEU;
    send_frame(frame);
    expect_flash();
    puts("C6 查询通过，等待、各上报模式及闪灯状态均回复五包，模式和灯效保持不变。");
    puts("串口闪灯检查通过：上电 MODE 不触发、0x56 普通 PS3 和 0xDD 闪灯 PS3 全参数检查、同步翻转、六种命令退出及重复进入。");
    return 0;
}
'''
with tempfile.TemporaryDirectory(prefix="serial_flash_", dir=ROOT / "tmp") as directory:
    path = Path(directory) / "flash.c"
    executable = Path(directory) / "flash.exe"
    path.write_text(program, encoding="utf-8")
    subprocess.run(["C:/msys64/mingw32/bin/gcc.exe", "-std=c99", "-Wall", "-Wextra", "-Werror",
                    "-finput-charset=UTF-8", "-I", str(ROOT / "2_CMSIS"),
                    str(path), "-o", str(executable)], check=True)
    subprocess.run([str(executable)], check=True, timeout=10)
