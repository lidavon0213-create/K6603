from pathlib import Path
import subprocess

# 复用实际寄存器映射和库宏，加入 R7 分压和施密特示例模型。
# 内部电阻采用典型值，中间电压区域按保持前态建模，不替代实板测量。
root = Path(__file__).resolve().parents[2]
out = Path(__file__).resolve().parent
base = (out/'register_model.h').read_text(encoding='utf-8')


def function(file, name):
    source = (root/file).read_text(encoding='utf-8')
    start = source.index('void ' + name + '(')
    begin = source.index('{', start)
    level = 1
    end = begin + 1
    while level:
        level += (source[end] == '{') - (source[end] == '}')
        end += 1
    return source[start:end]


model = r'''
static unsigned char key[3][6];
static unsigned char touch_key;
static unsigned char pressed[11];
static unsigned char input_levels[11];
static int high_scan_active;
static const unsigned char ports[11] = {0,0,1,0,1,0,0,2,1,0,1};
static const unsigned char masks[11] = {4,8,16,16,128,1,2,1,32,128,4};
static void refresh_inputs(void)
{
    unsigned int i;
    unsigned int active_pulldowns = 0;
    double up_conductance = 1.0 / 10000.0;
    double down_conductance = 0.0;
    double bus_voltage;
    /* R7 与内部上下拉使用手册典型值；按键接公共上拉端时才接入该节点。 */
    for (i = 0; i < 4; ++i)
    {
        unsigned char pu = ports[i] == 0 ? P0_PUE : P1_PUE;
        unsigned char pd = ports[i] == 0 ? P0_PDE : P1_PDE;
        if (pd & masks[i]) ++active_pulldowns;
        if (pressed[i] == 1)
        {
            if (pu & masks[i]) up_conductance += 1.0 / 10000.0;
            if (pd & masks[i]) down_conductance += 1.0 / 10000.0;
        }
    }
    if (high_scan_active) assert(active_pulldowns <= 1);
    bus_voltage = 3.0 * up_conductance / (up_conductance + down_conductance);
    for (i = 0; i < 11; ++i)
    {
        unsigned char pu = ports[i] == 0 ? P0_PUE : ports[i] == 1 ? P1_PUE : P2_PUE;
        unsigned char pd = ports[i] == 0 ? P0_PDE : ports[i] == 1 ? P1_PDE : P2_PDE;
        unsigned char *value = ports[i] == 0 ? &P0_DAT : ports[i] == 1 ? &P1_DAT : &P2_DAT;
        double voltage = pressed[i] == 1 ? bus_voltage :
                         pressed[i] == 2 ? 0.0 :
                         ((pu & masks[i]) && !(pd & masks[i])) ? 3.0 : 0.0;
        /* 中间区域按施密特保持上一状态建模，不冒充实物开关阈值测量。 */
        if (voltage >= 1.8) input_levels[i] = 1;
        if (voltage <= 0.8) input_levels[i] = 0;
        if (input_levels[i]) *value |= masks[i];
        else *value &= (unsigned char)~masks[i];
    }
}
#undef CLR_WDT
#define CLR_WDT refresh_inputs()
#define delay_time 0
void delay_1ms(unsigned int count) { (void)count; refresh_inputs(); }
void UART0_BRR_WR(unsigned int brr) { UART0_BRL = brr & 0xff; UART0_BRH = brr >> 8; }
'''
names = ['Key_New_init','Key_New_check_PullTouch','Key_New_check_DownTouch','Key_New_check_Key_Touch']
functions = [function('1_demo/Project/src/Key_New.c', n) for n in names]
functions += [function('1_demo/Project/src/Init.c', n) for n in ['PORT_Init','UART_Init']]
functions += [function('1_demo/Project/src/uart_rx.c', 'UART_Rx_Init')]
test = r'''
int main(void)
{
    unsigned int scenario, i, row, col;
    /* 每个复用口选择松开、高电平键、低电平键；另外七键分别选择松开或按下。 */
    const unsigned char high_row[4] = {0,0,0,0};
    const unsigned char high_col[4] = {4,3,1,0};
    const unsigned char low_row[11] = {1,0,1,1,2,2,2,2,0,2,2};
    const unsigned char low_col[11] = {5,2,1,0,3,5,4,2,5,0,1};
    memset(test_regs, 0xff, sizeof(test_regs));
    PORT_Init(); UART_Init(); Key_New_init();
    assert((P1_OE & 0x40) != 0 && (P1_IE & 0x40) == 0);
    assert((P1_PUE & 0x40) == 0 && (P1_PDE & 0x40) == 0);
    assert((P1_FUNC3 & 0x0f) == 2);
    assert((P2_FUNC0 & 0xf0) == 0);
    assert((P2_OE & 2) == 0 && (P2_IE & 2) == 0);
    assert((P2_PUE & 2) == 0 && (P2_PDE & 2) == 0);
    for (scenario = 0; scenario < 10368; ++scenario)
    {
        unsigned int n = scenario;
        unsigned char expected[3][6] = {{0}};
        memset(key, 0, sizeof(key));
        touch_key = 0;
        for (i = 0; i < 4; ++i) { pressed[i] = n % 3; n /= 3; }
        for (i = 4; i < 11; ++i) { pressed[i] = (n & 1) ? 2 : 0; n >>= 1; }
        for (i = 0; i < 11; ++i)
        {
            if (pressed[i] == 1) expected[high_row[i]][high_col[i]] = 1;
            if (pressed[i] == 2) expected[low_row[i]][low_col[i]] = 1;
        }
        refresh_inputs();
        high_scan_active = 1;
        Key_New_check_PullTouch();
        high_scan_active = 0;
        assert((P0_PUE & 0x1c) == 0x1c && (P0_PDE & 0x1c) == 0);
        assert((P1_PUE & 0x10) != 0 && (P1_PDE & 0x10) == 0);
        Key_New_check_DownTouch();
        Key_New_check_Key_Touch();
        for (row = 0; row < 3; ++row)
            for (col = 0; col < 6; ++col)
                assert(key[row][col] == expected[row][col]);
        assert(touch_key == (scenario != 0));
        assert((P0_OE & 0x9f) == 0 && (P1_OE & 0xb4) == 0 && (P2_OE & 1) == 0);
        assert((P0_IE & 0x9f) == 0x9f && (P1_IE & 0xb4) == 0xb4 && (P2_IE & 1) == 1);
        assert((P0_PUE & 0x9f) == 0x9f && (P1_PUE & 0xb4) == 0xb4 && (P2_PUE & 1) == 1);
        assert((P0_PDE & 0x9f) == 0 && (P1_PDE & 0xb4) == 0 && (P2_PDE & 1) == 0);
        assert((P1_FUNC3 & 0x0f) == 2 && (P2_FUNC0 & 0xf0) == 0);
        assert((P2_OE & 2) == 0 && (P2_IE & 2) == 0);
    }
    puts("10368 组按键组合通过：公共上拉分压及施密特模型、单路下拉约束、原按键标志位和 P16/P21 功能均符合预期。");
    return 0;
}
'''
src = out/'按键校验.c'
src.write_text(base + model + '\n'.join(functions) + test, encoding='utf-8')
exe = out/'按键校验.exe'
result = subprocess.run(['gcc','-std=c99','-finput-charset=UTF-8','-I',str(root/'2_CMSIS'),str(src),'-o',str(exe)], stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
if result.returncode:
    print(result.stdout.decode('utf-8',errors='replace')[:3000])
    raise SystemExit('按键校验程序编译失败。')
subprocess.run([str(exe)],check=True)

