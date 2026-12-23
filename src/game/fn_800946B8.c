#include "game.h"

void fn_80094978(s32, u16);
void fn_800A3F44(s32, s32);
void fn_800FE8C0(s32, s32, s32);
void fn_80129D10(s32, s32);

void fn_800946B8(void *arg0) {
    s32 temp_r30;
    u16 temp_r11;

    (*(u8 *)((u8 *)arg0 + 0x830)) = 0;
    temp_r30 = (*(s32 *)((u8 *)arg0 + 0xFE0));
    fn_800A3F44(arg0, 1);
    fn_800FE8C0(arg0, 1, 0);
    if ((*(s32 *)((u8 *)arg0 + 0x7A8)) & 0x200) {
        temp_r11 = (*(u16 *)((u8 *)arg0 + 0xA2));
        if ((s16) temp_r11 <= 3) {
            (*(u16 *)((u8 *)arg0 + 0xA2)) = (u16) (temp_r11 + 1);
            (*(f32 *)((u8 *)arg0 + 0xB0)) = (f32) 0.0f;
            fn_80129D10(1, 4);
            if ((s16) (*(u16 *)((u8 *)arg0 + 0xA2)) <= 0) {
                (*(u16 *)((u8 *)arg0 + 0xA2)) = 0U;
            }
            if ((s16) (*(u16 *)((u8 *)arg0 + 0xA2)) > 2) {
                (*(u16 *)((u8 *)arg0 + 0xA2)) = 3U;
            }
            if (temp_r30 != 0) {
                fn_80094978(arg0, (*(u16 *)((u8 *)arg0 + 0xA2)));
            }
        }
    }
}
