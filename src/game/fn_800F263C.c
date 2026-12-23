#include "game.h"

void fn_800F2DC4(s32);
void fn_800FE8C0(s32, s32, s32);

void fn_800F263C(void *arg0) {
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) (((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x700) & 0xFFFF6FFF);
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 1) {
        fn_800FE8C0(arg0, (void *)1, 2);
        return;
    }
    fn_800F2DC4(arg0);
    (*(u16 *)((u8 *)arg0 + 0xA2)) = 0xFF;
    fn_800FE8C0(arg0, 1, 0);
}
