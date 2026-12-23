#include "game.h"

s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_800F93A4(s32, s32, s32, s32, s32);
void fn_8018A344(s32, s32);

void fn_80134AE8(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    fn_800E28FC(0x14000000, 0xFF, 0, 0x78, 0);
    fn_8018A344(1, 0);
    lbl_803381B0->flagsA98 |= 0x1000;
    fn_800F93A4(((u8 *)player), 2, 0, 1, 5);
    (*(u16 *)((u8 *)arg0 + 0x9C)) = 0x64;
    (*(u8 *)((u8 *)arg0 + 0x90)) = 1;
}
