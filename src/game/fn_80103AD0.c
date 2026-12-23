#include "game.h"

void fn_800FF638(void *, s32);
s32 fn_800FFF8C();
s32 fn_80100D68(void *);
s32 fn_80105D04(void *);
s32 fn_8010AF28(void *);
extern s32 lbl_8026E958[];

void fn_80103AD0(void *arg0) {
    if ((fn_800FFF8C() == 0) && (fn_80100D68(arg0) == 0) && (fn_80105D04(arg0) == 0) && (fn_8010AF28(arg0) == 0) && (lbl_8026E958[0] & 0x100) && !((*(s32 *)((u8 *)lbl_803381B0 + 0xA88)) & 0x40000000)) {
        if ((s32) (*(u8 *)((u8 *)arg0 + 0x7E7)) == 0) {
            fn_800FF638(arg0, 0);
            return;
        }
        if ((((s32) (*(u8 *)((u8 *)arg0 + 0x10E4)) != 0) || ((s32) (*(u8 *)((u8 *)lbl_803381B0 + 0x160)) == 8)) && (!((*(s32 *)((u8 *)arg0 + 0x7E8)) & 0x200) || ((s32) (*(u8 *)((u8 *)lbl_803381B0 + 0x160)) == 7))) {
            fn_800FF638(arg0, 1);
        }
    }
}
