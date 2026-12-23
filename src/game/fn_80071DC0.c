#include "game.h"
#include "game_entity.h"
extern char lbl_80219758[];
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
GameEntity *fn_800C513C(s32, s32, GameVec3 *);
void fn_80005378(s32, s32, f32);
void fn_800DD9A0(GameEntity *, const char *);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_80071DC0(GameEntity *e) {
    GameVec3 out;
    GameEntity *spawned;
    fn_800067D0((s8)*((u8 *)e + 0x794), e->flags8C & 0x80000,
                (GameVec3 *)((u8 *)e + 0x60), (GameVec3 *)((u8 *)e + 0x6C), 0, &out, 0, 0);
    spawned = fn_800C513C(0x126, 1, &out);
    if (spawned != 0) {
        *(f32 *)((u8 *)spawned + 0x9C) = 0.4f;
        *(f32 *)((u8 *)spawned + 0x98) = 2.0f;
    }
    fn_80005378(2, 0x28, 25.0f);
    fn_800DD9A0(e, lbl_80219758);
    e->flags7A8 |= 0x80000000;
    fn_800FE8C0(e, 0, 0);
}
