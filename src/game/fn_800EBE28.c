#include "game.h"

s32 fn_800E348C(s32, s32, s32, s32, s32);
void fn_800FE8C0(s32, s32, s32);

void fn_800EBE28(void *arg0) {
    (*(u8 *)((u8 *)arg0 + 0x277)) = 0x80;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10);
    fn_800E348C(arg0, 0, 0, 1, 0);
    fn_800FE8C0(arg0, 1, 0);
}
