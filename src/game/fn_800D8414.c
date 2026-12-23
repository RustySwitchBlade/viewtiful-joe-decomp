#include "game.h"

void fn_800D8414(void *arg0, s32 arg1) {
    s32 var_ctr;
    u16 *temp_r9;
    u16 temp_r0;

    var_ctr = arg1;
    if (arg1 > 0) {
        do {
            if ((s32) (*(s32 *)((u8 *)arg0 + 0x8)) <= 0) {
                temp_r9 = (*(s32 *)((u8 *)arg0 + 0x4));
                temp_r0 = *temp_r9;
                (*(s32 *)((u8 *)arg0 + 0x8)) = (s32) temp_r0;
                if ((s32) temp_r0 != 0) {
                    (*(s32 *)((u8 *)arg0 + 0x4)) = (u16 *) (temp_r9 + 2);
                } else {
                    (*(s32 *)((u8 *)arg0 + 0x0)) = (s32) temp_r0;
                }
            }
            (*(s32 *)((u8 *)arg0 + 0x8)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x8)) - 1);
            var_ctr -= 1;
        } while (var_ctr != 0);
    }
}
