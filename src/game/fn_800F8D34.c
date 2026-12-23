#include "types.h"

int PADInit(void);
void PADSetSamplingRate(int value);
int PADReset(u32 mask);
extern s32 lbl_80338220;
extern s32 lbl_80338224;
extern s32 lbl_80338228;

void fn_800F8D34(void) {
    PADInit();
    PADSetSamplingRate(0);
    PADReset(0xF0000000);
    lbl_80338220 = 20;
    lbl_80338224 = 4;
    lbl_80338228 = 0;
}
