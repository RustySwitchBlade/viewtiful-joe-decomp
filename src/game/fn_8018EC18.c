#include "game.h"


void fn_8018EC18(void *arg0) {
    u8 temp_r0;

    (*(f32 *)((u8 *)arg0 + 0x2F0)) = (f32) (*(f32 *)((u8 *)arg0 + 0x2F4));
    (*(f32 *)((u8 *)arg0 + 0x2F4)) = (f32) -30000.0f;
    if (!((*(s32 *)((u8 *)arg0 + 0x174)) & 0x40) && ((temp_r0 = (*(u8 *)((u8 *)arg0 + 0x97)), (((s32) temp_r0 == 1) != 0)) || ((s32) temp_r0 == 3))) {
        (*(f32 *)((u8 *)arg0 + 0x974)) = (f32) 0.0f;
    }
}
