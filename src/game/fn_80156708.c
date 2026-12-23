#include "game.h"

void fn_800FE8C0(GameEntity *, s32, s32);
void fn_80129E1C(GameEntity *, s32, s32);

s32 fn_80156708(GameEntity *a, GameEntity *b, s32 flag)
{
    u32 *bits;

    if ((a->flagsA14 & 0x40000000) && (b->flagsA14 & 0x40000000)) {
        fn_800FE8C0(a, 1, 3);
        fn_800FE8C0(b, 1, 3);
        bits = &lbl_803381B0->flagsA90;
        *(u32 *)((u8 *)bits + ((flag >> 5) << 2)) |= 0x80000000 >> (flag & 31);
        fn_80129E1C(a, 5, 0);
        return 1;
    }
    if ((a->flagsA14 & 0x20000000) || (b->flagsA14 & 0x20000000)) {
        a->flagsA14 &= ~0x20000000;
        fn_800FE8C0(a, 1, 2);
        fn_800FE8C0(b, 1, 2);
        fn_80129E1C(a, 4, 0);
        return -1;
    }
    return 0;
}
