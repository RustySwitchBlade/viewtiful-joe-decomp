#include "game.h"

void fn_800E2288(void);
void fn_801A94E0(void);
void fn_801A9614(s32, s32, s32, s32, s32, s32);
void fn_801A9AE4(s32, s32, s32, s32, s32, s32, s32, s32);
void fn_801AD060(s32);
extern void *lbl_80338248;

typedef struct View0 { s32 v0; u8 pad4[0xC]; s32 v10; s32 v14; u8 pad18[0xAC]; s32 vC4; u8 padC8[0x4]; u8 vCC; } View0;
void fn_801AF4E4(void *arg0) {
    s32 temp_r0;
    s32 temp_r10;
    s32 var_r11;
    s32 var_r4;

    ((View0 *)lbl_80338248)->vC4 = (void *) (lbl_80338248 + 0xA1A0);
    ((View0 *)lbl_80338248)->vCC = 0x10;
    fn_801A94E0();
    var_r11 = 0x40;
    temp_r0 = ((View0 *)lbl_80338248)->v0;
    if (temp_r0 & 2) {
        var_r11 = ((View0 *)lbl_80338248)->v10;
    }
    temp_r10 = temp_r0 & 4;
    if (!(temp_r10 != 0)) {
        var_r4 = -0x100;
    } else {
        var_r4 = ((View0 *)lbl_80338248)->v14;
    }
    fn_801A9614(0, var_r4 | var_r11, 4, 5, 0, 0x10);
    fn_801A9AE4(0, 0, 0x200, 0x1C0, 0, 0, 0x100, 0x100);
    fn_801AD060(3);
    fn_800E2288();
}
