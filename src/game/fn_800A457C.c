#include "game.h"
#include "game_entity.h"

GameEntity *fn_800C503C(s16, s8, s32, s32);
s32 fn_80129D10(s32, s32);

void fn_800A457C(GameEntity *e, void (*callback)(GameEntity *, s32), f32 scale) {
    GameEntity *object;
    if (*(u8 *)((u8 *)e + 0x1041) == 2 && (lbl_803381B0->flagsAA4 & 0x08000000)) {
        return;
    }
    if (*(u8 *)((u8 *)e + 0x1041) != 1) {
        callback(e, 0x11F);
        fn_80129D10(0, 0x3F);
        object = fn_800C503C(0x127, 0, *(s32 *)((u8 *)e + 0x84), 0);
        if (object != 0) {
            *(u32 *)((u8 *)object + 0x10C) = 0x01040100;
            *(f32 *)((u8 *)object + 0x98) = scale * *(f32 *)((u8 *)e + 0x80);
            *(s16 *)((u8 *)object + 0xD4) = -1;
        }
    }
    *(s16 *)((u8 *)e + 0x1054) = 0;
    *(u8 *)((u8 *)e + 0x1041) = 1;
}
