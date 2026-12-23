#include "game.h"

void fn_800C49D4();
void fn_800DD838(void *);

void fn_800C8BD0(void *arg0) {
    fn_800C49D4();
    (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xD0)) | 0x20000);
    fn_800DD838(arg0);
    (*(u8 *)((u8 *)arg0 + 0xA4)) = 1;
}
