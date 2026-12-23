#include "game.h"

void fn_800FE8D8(s32, s32, s32, s32, s32);

void fn_8018A634(void *arg0, s32 arg1) {
    if (arg1 == 1) {
        fn_800FE8D8(arg0, 6, 0, 0, 0);
    }
    (*(u8 *)((u8 *)arg0 + 0x830)) = 0xFF;
    (*(s32 *)((u8 *)arg0 + 0x8C)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8C)) | 0x800000);
    (*(s32 *)((u8 *)arg0 + 0x7A8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0xFFFFFFFE);
    (*(u8 *)((u8 *)arg0 + 0x2BF)) = 0;
}
