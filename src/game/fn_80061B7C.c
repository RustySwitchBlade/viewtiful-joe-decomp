#include "game.h"
#include "game_entity.h"
void fn_80061C60(GameEntity *);
void fn_800A270C(GameEntity *, s32);
void fn_800A3F44(GameEntity *, s32);
void fn_800FE8C0(GameEntity *, s32, s32);

void fn_80061B7C(GameEntity *e) {
    u8 *record = (u8 *)e + 0x5e8;
    u32 flags;
    GameEntity *owner = *(GameEntity **)(record + 0xc0);
    if (e->kind90 == 3 || *(s16 *)(record + 0x102) == 0) return;
    flags = *(u32 *)((u8 *)e + 0xa14) & 0xF7FFFFFF;
    *(u32 *)((u8 *)e + 0xa14) = flags;
    if (e->state830 != 0xFF) {
        if (*(u32 *)((u8 *)owner + 0x5c) & 0x00010000) {
            if (*(u32 *)((u8 *)owner + 0x38) & 0x08000000) {
                *(u32 *)((u8 *)e + 0xa14) = flags | 0x08000000;
                fn_80061C60(e);
                fn_800A270C(e, 0x32);
                fn_800A3F44(e, 0xF);
            } else {
                *(u32 *)((u8 *)e + 0xa14) = flags | 0x08000000;
                fn_80061C60(e);
                fn_800A270C(e, 0x12C);
                fn_800A3F44(e, 0xF);
            }
        } else {
            fn_800A270C(e, 2);
        }
    }
    if (*(s16 *)((u8 *)e + 0xFAC) <= 0) fn_800FE8C0(e, 3, 0);
}
