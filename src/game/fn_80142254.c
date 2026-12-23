#include "game.h"

void fn_8009FEC0(s32, s32, s32);
void fn_800F93A4(s32, s32, s32, s32, s32);
void fn_8012A0E4(s32, s32);
void fn_8018A344(s32, s32);

void fn_80142254(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    lbl_803381B0->flagsA80 = lbl_803381B0->flagsA80 | 0xF0000 | 0x8000;
    fn_8012A0E4(0, 9);
    fn_8018A344(1, 0);
    fn_8009FEC0(0x26, 4, 6);
    fn_800F93A4(((u8 *)player), 0x30, 0, 1, 0);
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
