#include "game.h"

void AXSetVoicePriority(s32, s32);

void fn_80121E50(void *arg0, s32 arg1) {
    s16 temp_r9;
    s16 var_r0;
    s32 temp_r0;
    void *temp_r9_2;

    if (arg0 != NULL) {
        (*(u16 *)((u8 *)arg0 + 0x6A)) = 0;
        temp_r9 = -(s16) (*(u16 *)((u8 *)arg0 + 0x68));
        (*(s32 *)((u8 *)arg0 + 0x64)) = arg1;
        temp_r0 = temp_r9 / arg1;
        (*(u16 *)((u8 *)arg0 + 0x6C)) = (s16) temp_r0;
        if ((s16) temp_r0 == 0) {
            var_r0 = -1;
            if (temp_r9 > 0) {
                var_r0 = 1;
            }
            (*(u16 *)((u8 *)arg0 + 0x6C)) = var_r0;
        }
        (*(u16 *)((u8 *)arg0 + 0x6E)) = 0;
        AXSetVoicePriority((*(s32 *)((u8 *)arg0 + 0x10)), 1);
        temp_r9_2 = (*(s32 *)((u8 *)arg0 + 0x14));
        if (temp_r9_2 != NULL) {
            (*(u16 *)((u8 *)temp_r9_2 + 0x0)) = 0;
            (*(s32 *)((u8 *)temp_r9_2 + 0x14)) = 0;
        }
        (*(s32 *)((u8 *)arg0 + 0x14)) = NULL;
        (*(u16 *)((u8 *)arg0 + 0x0)) = (u16) (((*(u16 *)((u8 *)arg0 + 0x0)) & 0xFFF5) | 4);
    }
}
