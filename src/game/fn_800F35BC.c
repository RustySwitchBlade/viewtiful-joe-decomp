#include "game.h"

void fn_800FE8C0(void *, s32, s32);
extern f32 lbl_802029C8[];
extern f32 lbl_802029CC[];

void fn_800F35BC(void *arg0) {
    f32 var_f0;

    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFF6FFF) | 0x10);
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 1) {
        var_f0 = lbl_802029C8[0];
    } else {
        var_f0 = lbl_802029CC[0];
    }
    (*(f32 *)((u8 *)arg0 + 0xB0)) = var_f0;
    fn_800FE8C0(arg0, 1, 0);
    (*(s32 *)((u8 *)arg0 + 0x17C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x17C)) | 0x80000000) & 0x8FFFFFFF);
}
