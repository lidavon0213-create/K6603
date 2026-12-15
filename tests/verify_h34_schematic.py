"""执行实际初始化、按键扫描、ADC 和灯驱动，验证 H3.4 原理图引脚。"""
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]


def read(name):
    return (ROOT / name).read_text(encoding="utf-8-sig")


def function(source, name):
    match = re.search(r"(?:static\s+)?(?:void|u8|u16|uint16_t)\s+" + name + r"\s*\([^)]*\)\s*\{", source)
    if not match:
        raise AssertionError("未找到函数：" + name)
    opening = source.index("{", match.start())
    position = opening + 1
    depth = 1
    while depth:
        depth += (source[position] == "{") - (source[position] == "}")
        position += 1
    return source[match.start():position]


key_source = read("1_demo/Project/src/key.c")
adc_source = read("1_demo/Project/src/YG_adc_num.c")
init_source = read("1_demo/Project/src/Init.c")
interrupt_source = read("1_demo/Project/src/int.c")
light_source = read("1_demo/Project/src/conmonct_light.c")
uart_source = (ROOT / "Library/Source/lib_uart0.c").read_bytes().decode("gb18030")
program = read("tests/game_3_2/register_model.h") + r'''
#define u8 unsigned char
#define u16 unsigned int
#define uint16_t unsigned int
#define delay_time 5
#define abc_big_data 2000
#define abc_small_data 1900
#undef CLK_SHIFT_D
#define CLK_SHIFT_D (test_regs[0xff].byte)
static u8 key[16],LF,LB,LL,LR,RF,RB,RL,RR,L2,R2,continuous_flag,mode_touch_flag;
static volatile u8 light_mux_mode;
static u8 Rx_flag,tm1_cnt,tm1_max_cnt,wait_light_type;
static u16 LFB_first_data,LLR_first_data,RFB_first_data,RLR_first_data;
static unsigned int pressed,bounce,delays,adc_reads;
static unsigned int adc_values[32];
/* 按键编号：上下右左、Y/A/X/B、左右摇杆按下、R2、MODE、TURBO。 */
static unsigned char down(unsigned int bit) { return (pressed & (1U<<bit))!=0U; }
static void sample_inputs(void)
{
    P1_7=down(1) ? 0U : down(0) ? 1U : ((P1_PUE & 0x80U)!=0U);
    P1_6=down(3) ? 0U : down(2) ? 1U : ((P1_PUE & 0x40U)!=0U);
    P1_0=!down(4); P0_5=!down(5); P0_6=!down(6); P0_7=!down(7);
    P0_4=!down(8); P0_2=!down(9); P1_1=!down(10);
    P1_4=down(11) ? 0U : down(12) ? 1U : ((P1_PUE & 0x10U)!=0U);
    ADC_IF=1U;
}
#undef CLR_WDT
#define CLR_WDT sample_inputs()
void delay_1ms(unsigned int milliseconds)
{
    (void)milliseconds; delays++;
    if (bounce) { pressed=0U; }
    sample_inputs();
}
unsigned int ADC_DATA_RD(void) { adc_reads++; return adc_values[ADC_C0 & 31U]; }
u8 count_adc_percent(u8 channel,u8 way) { return channel*10U+way; }
'''
for name in ("UART0_BRR_WR",):
    program += function(uart_source, name)
for name in ("system_init", "PORT_Init", "UART_Init", "ADC_Init", "control_light"):
    program += function(init_source, name)
program += function(re.sub(r"\s+interrupt\s+\d+", "", interrupt_source), "INT1Interrupt")
program += function(light_source, "conmonct_wait_light_enable")
program += function(light_source, "conmonct_wait_light_disable")
for name in ("key_init", "clear_key", "key_Joystick_choose", "check_function_shoulder", "check_direction_mode"):
    program += function(key_source, name)
program += "\n#define tim_adc 0\n" + function(adc_source, "key_Joystick")
program += function(adc_source, "initial_axis") + function(adc_source, "choose_first_data")
program += "\n"
# 复用当前工程的组包和发送函数，仅用内存缓冲区替代串口。
data_source = read("1_demo/Project/src/data.c")
program += "\n".join(re.findall(r"^#define DEF_SET_BIT[0-7].*$", read("1_demo/Project/src/data.h"), re.M))
program += r'''
#define xdata
static u8 mode, frame[31], frame_len;
/**
 * 功能：按发送顺序记录串口字节。
 * 参数：value 为当前发送的字节。
 * 返回值：无。
 */
static void UART0_TX_DAT(u8 value)
{
    assert(frame_len < sizeof(frame));
    frame[frame_len++] = value;
}
'''
program += data_source[data_source.index("void send_data("):data_source.index("void CLR_data_buff(")]
program += function(data_source, "choose_mode")
program += function(key_source, "key_control_choose")
program += r'''
/**
 * 功能：核对扫描后的按键状态及数字扳机值。
 * 参数：mask 为模拟按下的按键位图。
 * 返回值：无。
 */
static void assert_keys(unsigned int mask)
{
    unsigned int i;
    unsigned char expected[16]={0};
    expected[8]=((mask&1U)!=0U && (mask&2U)==0U);
    expected[9]=((mask&2U)!=0U);
    expected[10]=((mask&4U)!=0U && (mask&8U)==0U);
    expected[11]=((mask&8U)!=0U);
    expected[15]=(mask>>4)&1U; expected[3]=(mask>>5)&1U;
    expected[7]=(mask>>6)&1U; expected[14]=(mask>>7)&1U;
    expected[4]=(mask>>8)&1U; expected[6]=(mask>>9)&1U;
    expected[12]=(mask>>11)&1U;
    for (i = 0U; i < 16U; ++i)
    {
        assert(key[i] == expected[i]);
    }
    assert(R2 == ((mask & (1U << 10)) ? 0xFFU : 0U));
    assert(L2==0U);
    assert(continuous_flag==((mask&(1U<<12)) && !(mask&(1U<<11)) ? 0xBBU : 0U));
    assert(mode_touch_flag==expected[12]);
}
/**
 * 功能：从 P11 扫描到实际组包，验证五种协议下按住和松开 R2 均不误报 R1。
 * 参数：无。
 * 返回值：无。
 */
static void check_r2_reports(void)
{
    unsigned int step, i;
    const u8 *payload = frame + 3;
    bounce = 0U;
    clear_key();
    for (mode = 1U; mode <= 5U; ++mode)
    {
        for (step = 0U; step < 4U; ++step)
        {
            u8 active = (step == 1U || step == 2U);
            u8 value = active ? 0xFFU : 0U;
            u8 crc = 0U;
            pressed = active ? (1U << 10) : 0U;
            frame_len = 0U;
            sample_inputs();
            key_control_choose();
            assert(frame_len >= 4U && frame[0] == 0xAAU && frame[1] == mode);
            for (i = 3U; i < frame_len - 1U; ++i)
            {
                crc ^= frame[i];
            }
            assert(crc == frame[frame_len - 1U]);
            assert(R2 == 0U && key[2] == 0U);
            if (mode == 1U)
            {
                assert(frame_len == 18U && !(payload[3] & 0x02U) && payload[5] == value);
            }
            else if (mode == 2U || mode == 3U)
            {
                assert(frame_len == 12U && (payload[6] & 0x0AU) == (active ? 0x08U : 0U));
            }
            else if (mode == 4U)
            {
                assert(frame_len == 14U && !(payload[6] & 0x80U));
                assert((payload[7] & 0x02U) == (active ? 0x02U : 0U) && payload[8] == value);
            }
            else
            {
                assert(frame_len == 31U && (payload[0] & 0xA0U) == (active ? 0x80U : 0U));
                assert(payload[16] == 0U && payload[18] == value);
            }
        }
    }
    puts("P11 数字 R2 通过五种协议的按下、持续按住、松开、R1 隔离和校验检查。");
}
/**
 * 功能：验证按键、摇杆采样和协议灯的引脚状态。
 * 参数：无。
 * 返回值：全部通过时返回 0。
 */
int main(void)
{
    unsigned int mask,i;
    memset(test_regs,0,sizeof(test_regs));
    /* 模拟旧复用残留，确认只保留 P12/P13 串口。 */
    P0_FUNC0=P0_FUNC1=P0_FUNC2=P0_FUNC3=0xFFU;
    P1_FUNC0=P1_FUNC1=P1_FUNC2=P1_FUNC3=P2_FUNC0=0xFFU;
    system_init(); PORT_Init(); UART_Init(); key_init(); ADC_Init();
    assert((CLK_C0&15U)==1U && UART0_BRL==69U && UART0_BRH==0U);
    assert(UART0_TXC==2U && UART0_RXC==1U && GIE && INT5_IE && (UART_IE&1U));
    assert(P1_FUNC1==0x22U);
    assert(P0_FUNC0==0U && P0_FUNC1==0U && P0_FUNC2==0U && P0_FUNC3==0U);
    assert(P1_FUNC0==0U && P1_FUNC2==0U && P1_FUNC3==0U && P2_FUNC0==0U);
    assert(P0_OE==0U && P1_OE==4U && (P2_OE&3U)==0U);
    assert(P0_IE==0xF4U && P1_IE==0xDBU && (P2_IE&3U)==0U);
    assert(P0_PUE==0xF4U && P1_PUE==0x1BU && (P2_PUE&3U)==0U);
    assert(P0_PDE==0U && P1_PDE==0U && (P2_PDE&3U)==0U);
    for(mask=0;mask<8192U;mask++)
    {
        pressed=mask; bounce=0U; mode_touch_flag=0U; clear_key(); sample_inputs();
        check_direction_mode(); check_function_shoulder();
        assert_keys(mask);
        /* 全部扫描不得驱动按钮或摇杆引脚。 */
        assert(P0_OE==0U && P1_OE==4U && (P2_OE&3U)==0U);
        key_Joystick_choose();
        assert(LF==12U && LB==11U && LL==23U && LR==24U);
        assert(RF==46U && RB==45U && RL==37U && RR==38U);
        assert(R2 == ((mask & (1U << 10)) ? 0xFFU : 0U) && key[2] == 0U);
    }
    /* 每个单键在消抖等待时松开，不应保留其按下标志。 */
    for(i=0;i<13;i++)
    {
        pressed=1U<<i; bounce=1U; mode_touch_flag=0U; clear_key(); sample_inputs();
        check_direction_mode(); check_function_shoulder(); assert_keys(0U);
    }
    bounce=0U; pressed=0U;
    adc_values[7]=2010U; adc_values[8]=1800U; adc_values[5]=1800U; adc_values[6]=2010U;
    assert(key_Joystick(1)==2010U && (ADC_C0&31U)==7U);
    assert(key_Joystick(2)==1800U && (ADC_C0&31U)==8U);
    assert(key_Joystick(3)==2010U && (ADC_C0&31U)==6U);
    assert(key_Joystick(4)==1800U && (ADC_C0&31U)==5U);
    i=adc_reads;
    assert(key_Joystick(5)==0U && key_Joystick(6)==0U && adc_reads==i);
    choose_first_data();
    assert(LFB_first_data==2000U && LLR_first_data==1900U);
    assert(RFB_first_data==1900U && RLR_first_data==2000U);
    /* XInput 共用 P15，安卓共用 P20，重复刷新时不能重置灯脚电平。 */
    for (i = 0U; i <= 5U; ++i)
    {
        control_light(i);
        assert(P0_OE == 0U && (P1_OE & ~0x20U) == 4U);
        assert((P1_IE & 0x20U) == 0U && (P2_IE & 1U) == 0U);
        assert((P1_OE & 0x20U) == ((i && i != 4U) ? 0x20U : 0U));
        assert((P2_OE & 1U) == ((i >= 2U && i <= 4U) ? 1U : 0U));
        assert(light_mux_mode == ((i == 1U || i == 4U) ? i : 0U));
        if (i == 1U || i == 4U)
        {
            unsigned int tick, high = 0U;
            unsigned char previous, idle = (i == 1U ? P20 : P15);
            assert(TMR1_C0 & 0x80U);
            for (tick = 0U; tick < 1000U; ++tick)
            {
                previous = (i == 1U ? P15 : P20);
                control_light(i);
                assert((i == 1U ? P15 : P20) == previous);
                TMR1_IF = 0U;
                INT1Interrupt();
                assert((i == 1U ? P15 : P20) == previous);
                TMR1_IF = 1U;
                INT1Interrupt();
                assert((i == 1U ? P15 : P20) != previous && !TMR1_IF);
                assert((i == 1U ? P20 : P15) == idle);
                assert((P1_OE & 0x20U) == (i == 1U ? 0x20U : 0U));
                assert((P2_OE & 1U) == (i == 4U ? 1U : 0U));
                high += (i == 1U ? P15 : P20);
            }
            assert(high == 500U);
            previous = (i == 1U ? P15 : P20);
            TMR3_EN;
            TMR1_IF = 1U;
            INT1Interrupt();
            assert((i == 1U ? P15 : P20) == previous);
            TMR3_DIS;
        }
        if (i == 2U || i == 3U)
        {
            assert(P15 == 0U && P20 == (i == 3U));
        }
        if (i == 5U)
        {
            assert(P15 == 0U);
        }
    }
    /* 退出分时模式时，仅等待连接需要保留定时器1计时。 */
    for (i = 0U; i < 2U; ++i)
    {
        unsigned char previous;
        Rx_flag = !i;
        control_light(1U);
        control_light(4U);
        assert(light_mux_mode == 4U && !(P1_OE & 0x20U));
        control_light(5U);
        assert(((TMR1_C0 & 0x80U) != 0U) == i && !light_mux_mode);
        previous = P20;
        TMR1_IF = 1U;
        INT1Interrupt();
        assert(P15 == 0U && P20 == previous);
    }
    Rx_flag = 1U;
    control_light(4U);
    control_light(1U);
    assert(light_mux_mode == 1U && !(P2_OE & 1U));
    control_light(0U);
    assert(!light_mux_mode && !(P1_OE & 0x20U) && !(P2_OE & 1U));
    /* 等待灯只亮单颗 LED，定时器继续计时但不得翻转灯脚。 */
    Rx_flag = 0U;
    TMR1_EN;
    for (i = 1U; i <= 4U; ++i)
    {
        unsigned char previous15, previous20;
        control_light(i <= 2U ? 1U : 4U);
        conmonct_wait_light_enable(i);
        assert(!light_mux_mode && (TMR1_C0 & 0x80U));
        assert((P1_OE & 0x20U) == ((i == 1U || i == 4U) ? 0x20U : 0U));
        assert((P2_OE & 1U) == ((i == 2U || i == 3U) ? 1U : 0U));
        assert((P1_OE & ~0x20U) == 4U && P0_OE == 0U);
        if (i == 1U || i == 4U)
        {
            assert(P15 == (i == 4U));
        }
        else
        {
            assert(P20 == (i == 3U));
        }
        previous15 = P15;
        previous20 = P20;
        TMR1_IF = 1U;
        INT1Interrupt();
        assert(P15 == previous15 && P20 == previous20);
    }
    tm1_max_cnt=50U; wait_light_type=5U;
    conmonct_wait_light_enable(5U);
    assert(tm1_max_cnt==60U && wait_light_type==1U);
    assert(!(P1_OE&0x20U) && !(P2_OE&1U) && (TMR1_C0&0x80U));
    conmonct_wait_light_enable(1U); conmonct_wait_light_disable();
    assert(!light_mux_mode && !(TMR1_C0&0x80U));
    assert(!(P1_OE&0x20U) && !(P2_OE&1U));
    check_r2_reports();
    puts("H3.4 原理图：18个IO配置、8192组按键组合、13组消抖、ADC通道与校准、灯极性检查通过。");
    return 0;
}
'''
with tempfile.TemporaryDirectory(prefix="h34_schematic_", dir=ROOT / "tmp") as directory:
    OUT = Path(directory)
    path = OUT / "board.c"
    executable = OUT / "board.exe"
    path.write_text(program, encoding="utf-8")
    subprocess.run(["C:/msys64/mingw32/bin/gcc.exe", "-std=c99", "-finput-charset=UTF-8", "-Wall", "-Wextra", "-Werror",
                    "-I", str(ROOT / "2_CMSIS"), str(path), "-o", str(executable)], check=True)
    subprocess.run([str(executable)], check=True, timeout=15)
