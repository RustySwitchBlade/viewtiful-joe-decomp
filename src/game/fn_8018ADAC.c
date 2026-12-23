#include "game.h"

s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_800E2A84(void);
void fn_8012A620(void);
void fn_801A936C(void);
extern s32 lbl_8026E954[];
extern s32 lbl_8026E958[];

s32 fn_8018ADAC(void *arg0, s32 arg1) {
    s32 temp_r9;
    s32 var_r0;
    s32 var_r11;
    u8 temp_r0;

    var_r11 = 0;
    if (lbl_803381B0->flags574 & 0x10) {
        var_r0 = lbl_8026E954[0];
    } else {
        var_r0 = lbl_8026E958[0];
    }
    temp_r9 = var_r0 & 0x10;
    if (temp_r9 != 0) {
        var_r11 = 1;
    }
    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x90));
    if (((s32) temp_r0 > arg1) && (temp_r0 <= 0x63U) && (var_r11 != 0)) {
        fn_801A936C();
        fn_800E2A84();
        (*(s32 *)((u8 *)arg0 + 0x198)) = fn_800E28FC(0x44000000, 0xFF, 0xFF, 0x14, 0);
        fn_8012A620();
        lbl_803381B0->flagsA70 |= 4;
        (*(u8 *)((u8 *)arg0 + 0x91)) = 0;
        (*(u8 *)((u8 *)arg0 + 0x92)) = 0;
        (*(u8 *)((u8 *)arg0 + 0x90)) = 0x64U;
        (*(u8 *)((u8 *)arg0 + 0x93)) = 0;
        return 1;
    }
    return 0;
}
