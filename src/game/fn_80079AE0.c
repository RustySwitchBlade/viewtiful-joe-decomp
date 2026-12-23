#include "game.h"
#include "game_entity.h"
extern f32 lbl_801FCCD0[];
extern f32 lbl_801FCCD4[];
extern f32 lbl_801FCCD8[];
void fn_80079BB4(GameEntity *, GameVec3 *, f32);
/* fn_800797E8 passes a second argument, which is not used here. */
void fn_80079AE0(GameEntity *e, f32 value) {
    f32 center = lbl_801FCCD0[0];
    GameVec3 p;
    p.x = *(f32 *)((u8 *)e + 0x19C) - center;
    p.y = *(f32 *)((u8 *)e + 0x1A0) - center;
    p.z = *(f32 *)((u8 *)e + 0x1A4) - center;
    fn_80079BB4(e, &p, lbl_801FCCD4[0]);
    p.x = *(f32 *)((u8 *)e + 0x19C) - center;
    p.y = *(f32 *)((u8 *)e + 0x1A0) - center;
    p.z = *(f32 *)((u8 *)e + 0x1A4);
    fn_80079BB4(e, &p, lbl_801FCCD8[0]);
    p.x = *(f32 *)((u8 *)e + 0x19C) - center;
    p.y = *(f32 *)((u8 *)e + 0x1A0) - center;
    p.z = *(f32 *)((u8 *)e + 0x1A4) + center;
    fn_80079BB4(e, &p, lbl_801FCCD4[0]);
}
