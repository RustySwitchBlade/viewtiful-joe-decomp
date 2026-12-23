#include "game.h"
#include "game_entity.h"

f32 sqrtf(f32);
f32 fn_800E90A4(const GameVec3 *a, const GameVec3 *b);

/* 1 when `position` is farther than `distance` from the vector19C of lbl_802C6280; always 0 while one of two
   flags of the global state is set. */
s32 fn_800EAC14(GameVec3 *position, f32 distance)
{
    GameEntity *player = &lbl_802C6280;

    if (lbl_803381B0->flagsA70 & 0x8001000) {
        return 0;
    }
    return sqrtf(fn_800E90A4(&player->vector19C, position)) > distance;
}
