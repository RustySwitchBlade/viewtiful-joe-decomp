#include "game.h"
#include "game_entity.h"
extern f32 lbl_801FB1F8[];
extern f32 lbl_801FB1FC[];
extern u8 lbl_802180DC[];
void fn_800E348C(GameEntity *, s32, s32, u32, s32);
s32 fn_800E36CC(GameEntity *);
void fn_800DD9A0(GameEntity *, const void *);
void PSVECScale(void *, GameVec3 *, f32);
void PSVECAdd(void *, void *, void *);
void fn_8006186C(GameEntity *);
void fn_800FE8C0(GameEntity *, s32, s32);

void fn_80060548(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    e->valueA4 += dt;
    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0, 0, 0x80000001, 2);
        e->valueA4 = lbl_801FB1F8[0];
        *(GameVec3 *)((u8 *)e + 0x25c) = e->transform.position;
        e->flags174 &= 0xFFCFFFFF;
        e->state92++;
        return;
    case 1: {
        GameVec3 scaled;
        fn_800E36CC(e);
        fn_800DD9A0(e, lbl_802180DC);
        PSVECScale((u8 *)e + 0x7c4, &scaled, dt);
        PSVECAdd((u8 *)e + 0x60, &scaled, (u8 *)e + 0x60);
        fn_8006186C(e);
        PSVECAdd((u8 *)e + 0x60, &scaled, &scaled);
        if (e->flags174 & 0x00300020) fn_800FE8C0(e, 3, 0);
        if (e->valueA4 > lbl_801FB1FC[0]) fn_800FE8C0(e, 3, 0);
        return;
    }
    }
}
