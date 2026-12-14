"""使用 4.2 实际源码对照应用收发协议；需要同级 4.2 项目及主机 GCC。"""
from pathlib import Path
import re
import subprocess


ROOT = Path(__file__).resolve().parents[1]
REFERENCE = ROOT.parent / "F062_TypeGame_4.2"
OUT = ROOT / "tmp" / "protocol_4_2_regression"
GCC = Path("C:/msys64/mingw32/bin/gcc.exe")
OUT.mkdir(parents=True, exist_ok=True)

COMMON = r'''
#include <stdint.h>
#include <stdio.h>
#define u8 uint8_t
#define u16 uint16_t
#define pdata
#define xdata
'''
for bit in range(8):
    COMMON += f"#define DEF_SET_BIT{bit} {1 << bit}\n"


def read(base, name):
    return (base / "1_demo/Project/src" / name).read_text(encoding="utf-8-sig")


def without_includes(source):
    return re.sub(r"^#include.*$", "", source, flags=re.M)


def function(source, name):
    match = re.search(r"\b(?:void|u8|u16)\s+" + name + r"\s*\([^)]*\)\s*\{", source)
    if not match:
        raise AssertionError("未找到函数：" + name)
    opening = source.index("{", match.start())
    return source[match.start():closing_brace(source, opening) + 1]


def closing_brace(source, opening):
    depth = 1
    position = opening + 1
    while depth:
        if source[position] == "{":
            depth += 1
        elif source[position] == "}":
            depth -= 1
        position += 1
    return position - 1


def run(name, source):
    path = OUT / (name + ".c")
    executable = OUT / (name + ".exe")
    path.write_text(COMMON + source, encoding="utf-8")
    subprocess.run([str(GCC), "-std=c99", "-O0", "-I", str(ROOT / "2_CMSIS"),
                    str(path), "-o", str(executable)], check=True)
    return subprocess.check_output([str(executable)])


def packets(base):
    preamble = r'''
#define TMR2_EN ((void)0)
#define TMR2_DIS ((void)0)
u16 min_cnt;
u8 send_data_len, key[16], LF,LB,LL,LR,RF,RB,RL,RR,L2,R2,continuous_flag;
u8 frame[40], frame_length;
void UART0_TX_DAT(u8 value) { frame[frame_length++] = value; }
void choose_mode(u8, u8 *);
void Dinput_data_mode1(u8 *,u8);
void Dinput_data_mode2(u8 *,u8);
void Xinput_data_mode(u8 *,u8);
void Android_data_mode(u8 *,u8);
void PS3_data_mode_27(u8 *,u8);
'''
    return preamble + without_includes(read(base, "data.c")) + r'''
static uint32_t seed = 17;
static u8 next(void) { seed=seed*1664525u+1013904223u; return seed>>24; }
int main(void)
{
    unsigned int i,j,m;
    u8 buffer[30];
    for (i=0;i<10028;i++)
    {
        for(j=0;j<16;j++) { key[j]=0; }
        LF=LB=LL=LR=RF=RB=RL=RR=L2=R2=continuous_flag=0;
        if(i>=1 && i<=16) { key[i-1]=1; }
        if(i==17) { L2=255; }
        if(i==18) { R2=255; }
        if(i==19) { continuous_flag=0xBB; }
        if(i==20) { LF=128; }
        if(i==21) { LB=128; }
        if(i==22) { LL=128; }
        if(i==23) { LR=128; }
        if(i==24) { RF=128; }
        if(i==25) { RB=128; }
        if(i==26) { RL=128; }
        if(i==27) { RR=128; }
        if(i>=28)
        {
            for(j=0;j<16;j++) { key[j]=next()&1; }
            LF=next()%129; LB=next()%129; LL=next()%129; LR=next()%129;
            RF=next()%129; RB=next()%129; RL=next()%129; RR=next()%129;
            L2=next(); R2=next(); continuous_flag=(next()&1) ? 0xBB : 0;
        }
        for(m=1;m<=5;m++)
        {
            for(j=0;j<30;j++) { buffer[j]=(i>=28 && (i&1)) ? next() : 0; }
            frame_length=0;
            mode=m;
            choose_mode(m,buffer);
            putchar(frame_length);
            fwrite(frame,1,frame_length,stdout);
            fwrite(buffer,1,30,stdout);
        }
    }
    return 0;
}
'''


def receive(base):
    source = without_includes(read(base, "Rx_Choose.c"))
    preamble = r'''
#define Headle_Value 0x55
#define End_Value 0xAA
u8 conmonct_frist,Rx_data_buff[5],Rx_cnt,Rx_flag,pwm_status,mode,wait_light_type;
u8 timer1,timer3,enable_calls,disable_calls;
void conmonct_wait_light_enable(u8 value) { (void)value; enable_calls++; }
void conmonct_wait_light_disable(void) { disable_calls++; }
'''
    for token in sorted(set(re.findall(r"\b(?:P\d\d_\w+|TMR\d_\w+)\b", source))):
        expression = {"TMR1_EN": "(timer1=1)", "TMR1_DIS": "(timer1=0)",
                      "TMR3_EN": "(timer3=1)", "TMR3_DIS": "(timer3=0)"}.get(token, "((void)0)")
        preamble += f"#define {token} {expression}\n"
    return preamble + source + r'''
int main(void)
{
    unsigned int command,param,invalid,initial;
    for(initial=0;initial<2;initial++)
    {
        for(command=0;command<256;command++)
        {
            for(param=0;param<3;param++)
            {
                for(invalid=0;invalid<3;invalid++)
                {
                    Rx_flag=initial ? 2 : 0; mode=3; conmonct_frist=initial;
                    timer1=1; timer3=initial; enable_calls=disable_calls=0;
                    Rx_data_buff[0]=invalid==1 ? 0 : 0x55;
                    Rx_data_buff[1]=command;
                    Rx_data_buff[2]=param==2 ? 0xFF : param;
                    Rx_data_buff[3]=0xA5;
                    Rx_data_buff[4]=invalid==2 ? 0 : 0xAA;
                    Reason_Rx_Data_Choose_Funtion();
                    printf("%u,%u,%u,%u,%u,%u,%u,%u\n",Rx_flag,mode,conmonct_frist,
                           Rx_data_buff[4],timer1,timer3,enable_calls,disable_calls);
                }
            }
        }
    }
    return 0;
}
'''


def inputs(base):
    source = read(base, "key.c")
    preamble = r'''
u8 key[16],LF,LB,LL,LR,RF,RB,RL,RR,L2,R2,continuous_flag;
u8 L_Trigger,R_Trigger,trigger_calls;
u8 count_adc_percent(u8 channel,u8 direction) { return channel*10+direction; }
u8 Trigger_Percent_L2(u8 channel,u8 trigger) { trigger_calls++; return 111; }
u8 Trigger_Percent_R2(u8 channel,u8 trigger) { trigger_calls++; return 222; }
'''
    return preamble + function(source, "key_Joystick_choose") + function(source, "clear_key") + r'''
int main(void)
{
    unsigned int j;
    L2=R2=continuous_flag=0; trigger_calls=0;
    key_Joystick_choose();
    printf("%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u\n",LF,LB,LL,LR,RF,RB,RL,RR,L2,R2,trigger_calls);
    for(j=0;j<16;j++) { key[j]=1; }
    L2=R2=255; continuous_flag=0xBB;
    clear_key();
    for(j=0;j<16;j++) { putchar(key[j]); }
    printf("%u,%u,%u\n",L2,R2,continuous_flag);
    return 0;
}
'''


def main_loop(base):
    source = read(base, "main.c")
    opening = source.index("{", source.index("while"))
    body = source[opening:closing_brace(source, opening) + 1]
    return r'''
#define CLR_WDT ((void)0)
u8 Rx_flag,conmonct_frist,text_mode,before_light,wait_light_type;
u8 samples,changes,waiting,disabled;
void Reason_Rx_Data_Choose_Funtion(void) {}
void choose_mode_value(void) { changes++; }
void key_control_choose(void) { samples++; }
void conmonct_wait_light_enable(u8 value) { (void)value; waiting++; }
void conmonct_wait_light_disable(void) { disabled++; }
int main(void)
{
    unsigned int flag,connected;
    for(flag=0;flag<3;flag++)
    {
        for(connected=0;connected<2;connected++)
        {
            Rx_flag=flag; conmonct_frist=connected; text_mode=0;
            before_light=wait_light_type=1; samples=changes=waiting=disabled=0;
''' + body + r'''
            printf("%u,%u,%u,%u,%u\n",samples,changes,waiting,disabled,conmonct_frist);
        }
    }
    return 0;
}
'''


def verify_uart():
    initialization = read(ROOT, "Init.c")
    model = (ROOT / "tests/game_3_2/register_model.h").read_text(encoding="utf-8")
    uart = (ROOT / "Library/Source/lib_uart0.c").read_bytes().decode("gb18030")
    program = model + r'''
#undef CLK_SHIFT_D
#define CLK_SHIFT_D (test_regs[0xff].byte)
void delay_1ms(u16 delay) { (void)delay; }
''' + function(uart, "UART0_BRR_WR") + function(initialization, "system_init")
    program += function(initialization, "PORT_Init") + function(initialization, "UART_Init")
    program += function(read(ROOT, "key.c"), "key_init") + r'''
int main(void)
{
    system_init(); PORT_Init(); UART_Init(); key_init();
    assert((CLK_C0 & 0x0FU)==1U);
    assert(P0_FUNC0==0x22U);
    assert((P0_OE & 1U)!=0U && (P0_IE & 1U)==0U);
    assert((P0_IE & 2U)!=0U && (P0_OE & 2U)==0U);
    assert(UART0_BRL==69U && UART0_BRH==0U);
    assert(UART0_RXC==1U && UART0_TXC==2U);
    assert(GIE && INT5_IE && (UART_IE & 1U));
    return 0;
}
'''
    run("uart_registers", program)
    print("串口寄存器：8 MHz、BRR=69、P00/P01、8N1 及接收中断检查通过")


def main():
    failures = []
    for name, transform in (("发送报文", packets), ("接收命令", receive),
                            ("输入采集", inputs), ("主循环发送条件", main_loop)):
        expected = run("reference_" + transform.__name__, transform(REFERENCE))
        actual = run("current_" + transform.__name__, transform(ROOT))
        if actual != expected:
            position = next((i for i, (a, b) in enumerate(zip(actual, expected)) if a != b), min(len(actual), len(expected)))
            failures.append(name)
            print(f"{name}：对照失败，首个差异位于输出偏移 {position}；当前 {len(actual)} 字节，参照 {len(expected)} 字节")
        else:
            print(name + "：对照通过")
    if failures:
        raise AssertionError("与 4.2 不一致：" + "、".join(failures))
    verify_uart()
    print("50140 帧及完整缓冲、4608 组接收命令、输入采集及主循环条件对照通过；不替代实板验证。")


if __name__ == "__main__":
    main()
