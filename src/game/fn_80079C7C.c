#include "game.h"

extern f32 lbl_801FCCEC[], lbl_801FCCF0[];
extern char ;
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
GameEntity *fn_800C513C(s32, s32, GameVec3 *);
void fn_8019C5C0(GameEntity *);
void fn_80079C7C(GameEntity *e) {
    GameVec3 out;
    GameEntity *spawned;
    fn_800067D0((s8)*((u8 *)e + 0x794), e->flags8C & 0x80000,
                (GameVec3 *)((u8 *)e + 0x60), (GameVec3 *)((u8 *)e + 0x6C), 0, &out, 0, 0);
    spawned = fn_800C513C(0x126, 1, &out);
    if (spawned != 0) {
        {
            f32 a = lbl_801FCCEC[0];
            f32 b = lbl_801FCCF0[0];
            *(f32 *)((u8 *)spawned + 0x9C) = a;
            *(f32 *)((u8 *)spawned + 0x98) = b;
        }
    }
    fn_8019C5C0(e);
}
