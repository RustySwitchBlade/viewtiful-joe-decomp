#include "game.h"
#include "game_entity.h"
void fn_800A270C(GameEntity *, s32);
void fn_80129E1C(GameEntity *, s32, s32);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_800935FC(GameEntity *e) {
    u8 *work = (u8 *)e + 0x5E8;
    u8 state = *((u8 *)e + 0x90);
    if (state != 3 && *(s16 *)(work + 0x102) != 0) {
        if (state == 2) {
            fn_800A270C(e, 100);
            fn_80129E1C(e, 4, 0);
        } else fn_80129E1C(e, 5, 0);
        if (*(s16 *)((u8 *)e + 0xFAC) <= 0) fn_800FE8C0(e, 3, 0);
    }
}
