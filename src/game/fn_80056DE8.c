#include "game.h"
#include "game_entity.h"

f32 fn_80033188(const void *, const void *);
void fn_800574E8(GameEntity *);
int fn_800E348C(GameEntity *, int, int, int, int);
void fn_800E36CC(GameEntity *);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(GameEntity *, int, int);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);

void fn_80056DE8(GameEntity *e) {
    f32 dt = lbl_803381B0->value52484;
    u8 state = e->state92;
    GameEntity *player = &lbl_802C6280;
    f32 y;

    switch (state) {
    case 0:
        if (e->flags7A8 & 0x200)
            fn_800574E8(e);
        fn_800E348C(e, 2, 0, 5, 3);
        *(u8 *)((u8 *)e + 0x830) = 0;
        e->flags8C &= ~0x8000;
        e->flags7A8 |= 0x10;
        if (!(lbl_803381B0->flagsA8C & 0x40000000)) {
            if (*(f32 *)((u8 *)e + 0x828) > e->transform.position.z)
                e->transform.rotation.y = 0.0f;
            else
                e->transform.rotation.y = 3.1415927f;
        } else if (fn_80033188((u8 *)e + 0x820, (u8 *)e + 0x60) < 0.0f) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = 3.1415927f;
        }
        *(u8 *)((u8 *)e + 0x7E7) = 2;
        *(f32 *)((u8 *)e + 0x7EC) = 24.0f;
        *(f32 *)((u8 *)e + 0x7F0) = -16.8f;
        *(u32 *)((u8 *)e + 0x7E8) = 0x80000100;
        *(u8 *)((u8 *)e + 0x2C0) = 0;
        e->valueA8 = 0.0f;
        e->state92++;
    case 1:
        fn_800E36CC(e);
        e->valueA8 += dt;
        if (e->valueA8 > 360.0f || *(u8 *)((u8 *)e + 0x2C0) != 0 || (e->flags174 & 0x20)) {
            fn_800FE8C0(e, 3, 0);
        } else if (e->transform.position.y <= *(f32 *)((u8 *)e + 0x2D4) + 40.0f && *(u8 *)((u8 *)e + 0x7E7) == 0) {
            fn_800FE8C0(e, 3, 0);
        } else {
            y = e->transform.position.y;
            if (y >= *(f32 *)((u8 *)e + 0x2E0)) {
                fn_800FE8C0(e, 3, 0);
            } else {
                fn_800FE970(player, e, 0, 0, 45.0f, 0x10020000, 10);
            }
        }
        break;
    }
    if (*(f32 *)((u8 *)e + 0x7EC) > 0.0f)
        *(f32 *)((u8 *)e + 0x7EC) += dt * 1.4f;
    else
        *(f32 *)((u8 *)e + 0x7EC) += dt * 0.7f;
    fn_800FE808(e, *(f32 *)((u8 *)e + 0x7F0) * dt, e->transform.rotation.y);
}
