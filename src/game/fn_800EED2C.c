#include "game.h"

void fn_800EED2C(void *arg0) {
    s32 *temp_r9;

    if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 0) {
        temp_r9 = (*(s32 *)((u8 *)arg0 + 0x304));
        *temp_r9 &= 0xFBFFFFFF;
    }
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
