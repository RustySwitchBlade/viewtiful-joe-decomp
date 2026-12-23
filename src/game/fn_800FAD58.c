#include "game.h"

void fn_800F947C(s32, s32, s32);
void fn_800FA450(s32, s32);
s32 fn_80129D10(s32, s32);

void fn_800FAD58(s32 arg0, void *arg1) {
    GameEntity *player = &lbl_802C6280;
    u8 temp_r11;
    u8 temp_r9;

    temp_r11 = (*(u8 *)((u8 *)arg1 + 0x1266));
    if ((s32) temp_r11 != 0) {
        (*(u8 *)((u8 *)arg1 + 0x1266)) = (u8) (temp_r11 - 1);
        fn_800FA450(((u8 *)player), 1);
    }
    temp_r9 = (*(u8 *)((u8 *)arg1 + 0x1267));
    if ((s32) temp_r9 != 0) {
        (*(u8 *)((u8 *)arg1 + 0x1267)) = (u8) (temp_r9 - 1);
        fn_800F947C(0, arg1 + 0x60, 3);
    }
    if (arg0 == 1) {
        fn_80129D10(0, 0x26);
        fn_80129D10(0, 0x4F);
    }
    if (arg0 == 2) {
        fn_80129D10(0, 0x27);
        fn_80129D10(0, 0x4E);
    }
    player->pad10E2[3] = 1;
}
