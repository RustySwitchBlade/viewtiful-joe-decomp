#include "game.h"

void fn_8011FD58(s32, s32);
void fn_80129C20(void);
void fn_80129C9C(void);
extern s16 lbl_802D9608[];

typedef struct View0 { u8 pad0[0xC8C]; s32 vC8C; u8 padC90[0x517AC]; u16 v5243C; u16 v5243E; u16 v52440; u16 v52442; } View0;
void fn_80129B94(void *arg0) {
    s32 temp_r10;

    lbl_802D9608[0] = 0;
    ((View0 *)lbl_803381B0)->v5243C = -1;
    ((View0 *)lbl_803381B0)->v52440 = -1;
    ((View0 *)lbl_803381B0)->v5243E = -1;
    ((View0 *)lbl_803381B0)->v52442 = -1;
    fn_80129C20();
    temp_r10 = ((View0 *)lbl_803381B0)->vC8C & 0xFFFF0000;
    if ((temp_r10 == 0x05030000) || ((s32) lbl_803381B0->modeC8C == 2) || (temp_r10 == 0x01000000)) {
        fn_80129C9C();
        return;
    }
    fn_8011FD58(1, 0);
}
