#include "game.h"

void fn_800FE8C0(s32, s32, s32);

void fn_80074210(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    s32 temp_r9;

    temp_r9 = (*(s32 *)((u8 *)arg0 + 0x790)) & 0x40000;
    if (temp_r9 != 0) {
        fn_800FE8C0(arg0, (void *)2, 0);
    }
    if (((s32) (*(s32 *)((u8 *)arg0 + 0x304)) == (s32) (*(s32 *)(((u8 *)player) + 0x308))) && ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) != 3)) {
        fn_800FE8C0(arg0, 2, 0);
    }
}
