#include "game.h"
#include "game_entity.h"
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_80077E0C(GameEntity *e) {
    u8 *work = (u8 *)e + 0x5E8;
    void *source;
    if (*(s16 *)(work + 0x102) != 0) {
        source = *(void **)(work + 0xC0);
        e->valueFAC = 0x3E8;
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            if (*(u32 *)((u8 *)source + 0x38) & 0x10) fn_800FE8C0(e, 2, 5);
            else fn_800FE8C0(e, 2, 4);
        }
    }
}
