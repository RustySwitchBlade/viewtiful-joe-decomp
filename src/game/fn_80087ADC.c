#include "game.h"
#include "game_entity.h"
void fn_800A270C(GameEntity *, s32);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_80087ADC(GameEntity *e) {
    u8 *work = (u8 *)e + 0x5E8;
    if (*((u8 *)e + 0x90) != 3 && *(s16 *)(work + 0x102) != 0) {
        if (*((u8 *)e + 0x830) != 0xFF) fn_800A270C(e, 0x32);
        if (*(s16 *)((u8 *)e + 0xFAC) <= 0) fn_800FE8C0(e, 3, 0);
    }
}
