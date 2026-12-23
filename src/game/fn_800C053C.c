#include "game.h"

void fn_800C053C(void *arg0) {
    (*(s32 *)((u8 *)(*(s32 *)((u8 *)arg0 + 0x304)) + 0xC)) = (void *) (arg0 + 0x220);
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x10100000);
}
