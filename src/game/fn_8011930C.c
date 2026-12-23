#include "game.h"

s32 fn_80009728(s32);
void fn_8011A628(s32, s32);
s32 fn_80129D10(s32, s32);
extern s32 lbl_8026E958[];
extern void *lbl_80338100;

void fn_8011930C(void) {
    s32 temp_r3;

    temp_r3 = fn_80009728(4);
    if (temp_r3 == 0) {
        (*(s32 *)((u8 *)lbl_80338100 + 0x34)) = temp_r3;
        fn_8011A628(0xB, 0);
    } else if (temp_r3 == 1) {
        (*(s32 *)((u8 *)lbl_80338100 + 0x34)) = temp_r3;
        fn_8011A628(0xB, 0);
    }
    if (lbl_8026E958[0] & 0x200) {
        fn_80129D10(1, 4);
        (*(s32 *)((u8 *)lbl_80338100 + 0x34)) = -1;
        fn_8011A628(1, 0);
    }
}
