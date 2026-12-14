
#include <assert.h>
#include <stdio.h>
#include <string.h>
unsigned char eeprom[128], GIE, unlock_ok=1, program_ok=1;
unsigned char IAP_PR,IAP_AS,IAP_AL,IAP_AH,IAP_D,IAP_C0,IAP_C1;
unsigned int attempts;
#define GIE_DIS GIE=0
#define CLR_WDT ((void)0)
static void program_byte(void)
{
    assert(GIE==0 && IAP_PR==1 && IAP_AS==0x5A);
    assert(IAP_AL==5 && IAP_AH==0x82 && IAP_D==0xC1);
    assert(IAP_C0==1 && IAP_C1==0x34);
    ++attempts;
    if(program_ok) { eeprom[IAP_AL]=IAP_D; }
}
unsigned char App_UpgradeWriteMarker(void)
{
	unsigned char attempts = 3U;
	unsigned char success = 0U;

	if (eeprom[5] == 0xC1U)
	{
		return 1U;
	}
	GIE_DIS;
	IAP_PR = unlock_ok;
	if (IAP_PR == 1U)
	{
		IAP_AS = 0x5AU;
		do
		{
			CLR_WDT;
			IAP_AL = 0x05U;
			IAP_AH = 0x82U;
			IAP_D = 0xC1U;
			IAP_C0 = 1U;
			IAP_C1 = 0x34U; program_byte();
			IAP_C0 = 0U;
			if (eeprom[5] == 0xC1U)
			{
				success = 1U;
				break;
			}
			--attempts;
		} while (attempts != 0U);
	}
	IAP_PR = 0x53U;
	CLR_WDT;
	return success;
}

int main(void)
{
    unsigned int i;
    memset(eeprom,0xA6,sizeof(eeprom));
    GIE=1;
    assert(App_UpgradeWriteMarker()==1);
    assert(eeprom[5]==0xC1 && attempts==1 && GIE==0 && IAP_PR==0x53);
    for(i=0;i<128;i++) { assert(eeprom[i]==(i==5 ? 0xC1 : 0xA6)); }
    GIE=1;
    assert(App_UpgradeWriteMarker()==1);
    assert(GIE==1);
    assert(attempts==1); /* 已有标记时不重复编程。 */
    eeprom[5]=0xFF; attempts=0; program_ok=0; GIE=0;
    assert(App_UpgradeWriteMarker()==0);
    assert(attempts==3 && eeprom[5]==0xFF && GIE==0 && IAP_PR==0x53);
    attempts=0; unlock_ok=0; GIE=1;
    assert(App_UpgradeWriteMarker()==0);
    assert(attempts==0 && GIE==0 && IAP_PR==0x53);
    puts("EEPROM 返回值、地址、数据、幂等、有限重试及锁定检查通过");
    return 0;
}
