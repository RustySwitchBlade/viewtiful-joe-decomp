#include "game.h"
#include "game_entity.h"

u8 fn_800A3F44(GameEntity *e, s32 n) {
    if (*(f32 *)((u8 *)e + 0x103C) < n) {
        *(f32 *)((u8 *)e + 0x103C) = (u32)n;
    }
    return *(f32 *)((u8 *)e + 0x103C);
}
