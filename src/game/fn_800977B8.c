#include "game.h"

void fn_800A270C(s32, s32);
void fn_800FE8C0(s32, s32, s32);

void fn_800977B8(void *arg0) {
    s32 temp_r9_2;
    void *temp_r9;

    temp_r9 = arg0 + 0x5E8;
    if (((s32) (*(u8 *)((u8 *)arg0 + 0x90)) != 3) && ((s16) (*(s16 *)((u8 *)temp_r9 + 0x102)) != 0)) {
        temp_r9_2 = (*(s32 *)((u8 *)(*(s32 *)((u8 *)temp_r9 + 0xC0)) + 0x38)) & 1;
        if (temp_r9_2 != 0) {
            if ((s32) (*(u8 *)((u8 *)arg0 + 0x830)) != 0xFF) {
                fn_800A270C(arg0, 0x32);
            }
            if ((s16) (*(s16 *)((u8 *)arg0 + 0xFAC)) <= 0) {
                fn_800FE8C0(arg0, 3, 0);
            }
        }
    }
}
