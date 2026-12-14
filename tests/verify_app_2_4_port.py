"""保留与原始 2.4 压缩包的四轴校准对照；报文已由 4.2 协议测试覆盖。"""
from pathlib import Path
import re
import subprocess
import zipfile

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "tmp" / "app_2_4_regression"
OUT.mkdir(parents=True, exist_ok=True)
GCC = Path("C:/msys64/mingw32/bin/gcc.exe")


def decode(raw):
    for encoding in ("utf-8-sig", "gb18030"):
        try:
            return raw.decode(encoding).replace("\r", "")
        except UnicodeError:
            pass
    raise ValueError("源码编码无法识别")


def run_source(name, source):
    path = OUT / (name + ".c")
    exe = OUT / (name + ".exe")
    path.write_text(source, encoding="utf-8")
    subprocess.run([str(GCC), "-std=c99", "-O0", str(path), "-o", str(exe)], check=True)
    return subprocess.check_output([str(exe)])


def calibration_source(source):
    begin = source.index("void choose_first_data(void)")
    helper = source.find("static u16 initial_axis")
    if helper >= 0:
        begin = helper
    end = source.index("u8 count_adc_percent", begin)
    return r'''
#include <stdint.h>
#include <stdio.h>
#define u8 uint8_t
#define u16 uint16_t
#define abc_big_data 2000
#define abc_small_data 1900
u16 LFB_first_data,LLR_first_data,RFB_first_data,RLR_first_data,inputs[5];
u16 key_Joystick(u8 ch) { return inputs[ch]; }
''' + source[begin:end] + r'''
int main(void)
{
    unsigned int i,j;
    for(i=0;i<4096;i++)
    {
        for(j=1;j<=4;j++) { inputs[j]=(i+j-1)%4096; }
        choose_first_data();
        printf("%u,%u,%u,%u\n",LFB_first_data,LLR_first_data,RFB_first_data,RLR_first_data);
    }
    return 0;
}
'''


with zipfile.ZipFile(ROOT.parent / "F062_TypeGame_2.4.zip") as archive:
    for file, transform in (("YG_adc_num.c", calibration_source),):
        reference = decode(archive.read("F062_TypeGame_2.4/1_demo/Project/src/" + file))
        current = (ROOT / "1_demo/Project/src" / file).read_text(encoding="utf-8")
        expected = run_source("reference_" + file[:-2], transform(reference))
        actual = run_source("ported_" + file[:-2], transform(current))
        if actual != expected:
            raise AssertionError(file + " 移植前后输出不一致")
        print(file + "：对照通过")
print("4096 组四轴中心值对照通过；应用报文请运行 verify_app_4_2_protocol.py 对照 4.2。")
