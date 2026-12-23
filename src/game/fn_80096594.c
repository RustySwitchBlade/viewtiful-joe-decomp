#include "game.h"

void fn_80096F4C(s32);
s32 fn_80126AC0(s32, s32);
void fn_8012A094(s32, s32);
void fn_8012A7CC(s32, s32, s32, s32);

void fn_80096594(void *arg0) {
    fn_8012A7CC(arg0 + 0xB38, arg0 + 0x19C, 0x10, (s16) fn_80126AC0((u16) (s8) (*(u8 *)((u8 *)arg0 + 0x795)), 2));
    if ((lbl_803381B0->flagsA70 & 0x08000000) && !((*(s32 *)((u8 *)arg0 + 0xA14)) & 0x400000)) {
        fn_8012A094((*(s32 *)((u8 *)arg0 + 0xB38)), 0);
    }
    fn_80096F4C(arg0);
}
