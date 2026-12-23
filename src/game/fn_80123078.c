#include "game.h"

void fn_80123938(s32);
void SYNSetMasterVolume(s32, s32);

void fn_80123078(void *arg0) {
    s32 temp_r9;

    temp_r9 = (*(u16 *)((u8 *)arg0 + 0xA)) & 1;
    if (temp_r9 != 0) {
        fn_80123938(arg0);
        SYNSetMasterVolume(arg0 + 0x24, (*(s32 *)((u8 *)arg0 + 0x18)));
    }
    (*(u16 *)((u8 *)arg0 + 0xA)) = 0U;
}
