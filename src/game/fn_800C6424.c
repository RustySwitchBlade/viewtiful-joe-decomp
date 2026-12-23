#include "game.h"

s32 fn_800C4C4C(s32);

void fn_800C6424(void *arg0) {
    f32 temp_f13;

    temp_f13 = (*(f32 *)((u8 *)arg0 + 0xC4));
    (*(f32 *)((u8 *)arg0 + 0xB4)) = (f32) ((*(f32 *)((u8 *)arg0 + 0xB4)) * temp_f13);
    if (fn_800C4C4C(arg0) == 1) {
        (*(s32 *)((u8 *)arg0 + 0xD0)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xD0)) | 1);
    }
}
