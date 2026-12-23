#include "game.h"

void fn_800DD9A0(s32, s32);
void fn_800FE8C0(s32, s32, s32);
extern f32 lbl_801FAAB0[];
extern u8 lbl_80217A08[];
extern u8 lbl_80217A40[];

void fn_80057900(void *arg0) {
    (*(f32 *)((u8 *)arg0 + 0x2E8)) = lbl_801FAAB0[0];
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) & 0xFFFFF8FF) | 0x10);
    fn_800DD9A0(arg0, lbl_80217A08);
    __asm__ volatile("" ::: "memory");
    fn_800DD9A0(arg0, lbl_80217A40);
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 0) {
        fn_800FE8C0(arg0, 1, 1);
        return;
    }
    fn_800FE8C0(arg0, 1, 4);
}
