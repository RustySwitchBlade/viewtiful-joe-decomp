#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_800EC204(void *arg0) {
    (*(u8 *)((u8 *)arg0 + 0x277)) = 0x80;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10);
    fn_800FE8C0(arg0, 1, 0);
}
