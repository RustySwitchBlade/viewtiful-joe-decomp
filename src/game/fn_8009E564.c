#include "game.h"

void fn_8009E564(void *arg0, s32 arg1) {
    s32 *temp_r11;

    temp_r11 = (*(s32 *)((u8 *)arg0 + 0x304));
    (*(s32 *)((u8 *)arg0 + 0x1060)) = arg1;
    (*(s32 *)((u8 *)arg0 + 0xA14)) = (s32) ((*(s32 *)((u8 *)arg0 + 0xA14)) | 0x88000000);
    (*(s32 *)((u8 *)arg0 + 0x790)) = (s32) ((*(s32 *)((u8 *)arg0 + 0x790)) | 0x08000000);
    if (temp_r11 != NULL) {
        *temp_r11 &= 0xFBFFFFFF;
    }
}
