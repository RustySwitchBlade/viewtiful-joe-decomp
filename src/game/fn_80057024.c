#include "game.h"
#include "game_entity.h"

extern const f32 lbl_801FAA08[];
extern const f32 lbl_801FAA0C[];
extern const f32 lbl_801FAA10[];
extern const f32 lbl_801FAA14[];
extern const f32 lbl_801FAA18[];
extern const f32 lbl_801FAA1C[];
extern const f32 lbl_801FAA20[];
extern const f32 lbl_801FAA24[];
extern const f32 lbl_801FAA28[];
f32 fn_80033188(GameVec3*, GameVec3*);
void fn_800574E8(GameEntity*);
void fn_800E348C(GameEntity*, int, int, int, int);
void fn_800E36CC(void*);
void fn_800FE808(GameEntity*, f32, f32);
void fn_800FE8C0(GameEntity*, int, int);
struct HitRecord* fn_800FE970(GameEntity*, GameEntity*, s32, GameVec3*, f32, u32, s8);

void fn_80057024(GameEntity* e) {
    GameEntity* player = &lbl_802C6280;
    register f32 dt __asm__("fr31") = lbl_803381B0->value52484;
    register f32 initial __asm__("fr0") = lbl_801FAA08[0];
    f32 temp;
    f32 step;

    e->value7EC = dt * initial;
    switch (e->state92) {
    case 0:
        if (e->flags7A8 & 0x200) {
            fn_800574E8(e);
        }
        fn_800E348C(e, 2, 0, 5, 3);
        e->state830 = 0;
        e->flags8C &= ~0x8000;
        e->flags7A8 |= 0x10;
        if ((lbl_803381B0->flagsA8C & 0x40000000) != 0) {
            if (fn_80033188(&e->target820, &e->transform.position) < lbl_801FAA0C[0]) {
                e->transform.rotation.y = lbl_801FAA0C[0];
            } else {
                e->transform.rotation.y = lbl_801FAA10[0];
            }
        } else if (e->target820.z > e->transform.position.z) {
            e->transform.rotation.y = lbl_801FAA0C[0];
        } else {
            e->transform.rotation.y = lbl_801FAA10[0];
        }
        e->valueA4 = lbl_801FAA14[0];
        e->angle7B0 = e->transform.position.y;
        e->valueA8 = lbl_801FAA0C[0];
        e->target7B8.y = lbl_801FAA0C[0];
        *(u8 *)((u8 *)e + 0x2c0) = 0;
        e->state92++;
    case 1:
        fn_800E36CC(e);
        step = lbl_801FAA0C[0];
        if (e->valueA4 > step) {
            e->transform.position.y = e->angle7B0 + e->target7B8.y;
        }
        temp = dt * lbl_801FAA18[0] + e->target7B8.y;
        e->target7B8.y = temp;
        if (temp > lbl_801FAA1C[0]) {
            e->target7B8.y = lbl_801FAA1C[0];
        }
        e->speed7F0 = lbl_801FAA20[0];
        fn_800FE808(e, dt * lbl_801FAA20[0], e->transform.rotation.y);
        temp = e->valueA4 - dt;
        e->valueA4 = temp;
        if (temp < step) {
            if (e->transform.position.y <= e->referenceY) {
                fn_800FE8C0(e, 3, 0);
            }
        }
        temp = e->valueA8 + dt;
        e->valueA8 = temp;
        if (temp > lbl_801FAA24[0] || *(u8 *)((u8 *)e + 0x2c0) != 0 || (e->flags174 & 0x20) || e->transform.position.y >= e->limit2E0) {
            fn_800FE8C0(e, 3, 0);
        } else {
            fn_800FE970(player, e, 0, 0, lbl_801FAA28[0], 0x10020000, 10);
        }
        break;
    }
}
