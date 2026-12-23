#include "game.h"
#include "game_entity.h"
extern f32 lbl_801FB200[];
extern u8 lbl_802180DC[];
extern GameVec3 lbl_802C62E0;
void fn_800E348C(GameEntity *, s32, s32, u32, s32);
s32 fn_800E36CC(GameEntity *);
void fn_800DD9A0(GameEntity *, const void *);
void PSVECSubtract(GameVec3 *, GameVec3 *, GameVec3 *);
f32 PSVECMag(GameVec3 *);
void PSVECScale(void *, GameVec3 *, f32);
void PSVECAdd(void *, void *, void *);
void fn_8006186C(GameEntity *);
void fn_800FE8C0(GameEntity *, s32, s32);

void fn_800606A8(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    GameVec3 temp;
    e->valueA4 += dt;
    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0, 0, 0x80000001, 2);
        e->valueA4 = lbl_801FB200[0];
        *(GameVec3 *)((u8 *)e + 0x25c) = e->transform.position;
        e->flags174 &= 0xFFCFFFFF;
        e->state92++;
        break;
    case 1: {
        f32 distance;
        fn_800E36CC(e);
        PSVECSubtract(&lbl_802C62E0, &e->transform.position, &temp);
        distance = PSVECMag(&temp);
        if (distance < lbl_801FB200[0]) distance = -distance;
        if (*(f32 *)((u8 *)e + 0x26c) > distance) {
            PSVECSubtract(&lbl_802C62E0, &e->transform.position, (GameVec3 *)((u8 *)e + 0x7c4));
            fn_800EA3D0((GameVec3 *)((u8 *)e + 0x7c4), (GameVec3 *)((u8 *)e + 0x7c4));
            e->state92++;
        }
        break;
    }
    case 2: {
        fn_800DD9A0(e, lbl_802180DC);
        PSVECScale((u8 *)e + 0x7c4, &temp, dt * *(f32 *)((u8 *)e + 0x268));
        PSVECAdd(&e->transform.position, &temp, &e->transform.position);
        fn_8006186C(e);
        PSVECAdd(&e->transform.position, &temp, &temp);
        if (e->flags174 & 0x00300020) fn_800FE8C0(e, 3, 0);
        break;
    }
    }
}
