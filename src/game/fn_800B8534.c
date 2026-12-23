#include "game.h"

extern const f32 lbl_801FFD7C[];
extern const f32 lbl_801FFD80[];
extern void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32, s32);
extern void fn_80129D10(s32, s32);
extern GameEntity *fn_800C513C(s32, s32, void *);

void fn_800B8534(GameEntity *e) {
    GameVec3 out;
    GameEntity *object;

    fn_80129D10(1, 9);
    fn_800067D0((s8)e->group794, e->flags8C & 0x80000,
        &e->transform.position, &e->transform.rotation, 0, &out, 0, 0);
    object = fn_800C513C(0x126, 1, &out);
    if (object != 0) {
        *(f32 *)((u8 *)object + 0x9C) = lbl_801FFD7C[0];
        *(f32 *)((u8 *)object + 0x98) = lbl_801FFD80[0];
    }
    e->flags7A8 |= 0x80000000;
}
