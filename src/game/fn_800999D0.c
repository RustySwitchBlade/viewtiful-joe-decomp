#include "game.h"

void fn_800999D0(void *arg0) {
    s32 temp_r9_2;
    void *temp_r11;
    void *temp_r9;

    temp_r9 = arg0 + 0x5E8;
    temp_r11 = (*(s32 *)((u8 *)temp_r9 + 0xC0));
    if (((s32) (*(u8 *)((u8 *)arg0 + 0x90)) != 3) && ((s16) (*(s16 *)((u8 *)temp_r9 + 0x102)) != 0) && ((s32) (*(u8 *)((u8 *)arg0 + 0x830)) != 0xFF)) {
        temp_r9_2 = (*(s32 *)((u8 *)arg0 + 0xA14)) & 0xDFFFFFFF;
        (*(s32 *)((u8 *)arg0 + 0xA14)) = temp_r9_2;
        if ((temp_r11 != NULL) && ((*(s32 *)((u8 *)temp_r11 + 0x5C)) & 1)) {
            (*(s32 *)((u8 *)arg0 + 0xA14)) = (s32) (temp_r9_2 | 0x20000000);
        }
    }
}
