#include "game.h"
extern const f32 lbl_801FA950[];
extern const f32 lbl_801FA954[];
extern const f32 lbl_801FA958[];
extern const f32 lbl_801FA95C[];
extern void (*lbl_802178B8[])(GameEntity *);
extern u8 lbl_802178F8[];
void fn_800A28EC(GameEntity *e, int a);
void fn_800A402C(GameEntity *e);
void fn_800DD9A0(GameEntity *e, void *a);
void fn_800DD4C4(GameEntity *e);

void fn_800563E4(GameEntity *e) {
    Game *g = lbl_803381B0;
    f32 dt = g->value52484;
    e->value100 = g->value52478;
    if (g->value52430 == 0) {
        e->mode15B = 0;
    }
    if (e->mode15B == 0) {
        if (e->transform.position.y > *(f32 *)((u8 *)e + 0x2E0)) {
            *(f32 *)((u8 *)e + 0x260) = *(f32 *)((u8 *)e + 0x2E0);
            e->transform.position.y = *(f32 *)((u8 *)e + 0x2E0);
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            e->value7EC -= dt * lbl_801FA950[0];
            if (e->value7EC < lbl_801FA954[0]) {
                e->value7EC = lbl_801FA954[0];
            }
            e->transform.position.y += e->value7EC * dt;
        }
        if (e->transform.position.y < *(f32 *)((u8 *)e + 0x2D4) + lbl_801FA958[0]) {
            f32 v = *(f32 *)((u8 *)e + 0x2D4) + lbl_801FA958[0];
            int zero = 0;
            e->transform.position.y = v;
            e->speed7F0 = lbl_801FA95C[0];
            e->state7E7 = zero;
            __asm__ volatile("" ::: "memory");
            *(f32 *)((u8 *)e + 0x260) = v;
            e->flags7E8 = zero;
            e->value7EC = lbl_801FA95C[0];
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            lbl_802178B8[e->kind90](e);
        } else {
            e->state830 = 0;
        }
        e->transform.position.x = lbl_801FA95C[0];
    } else if (e->mode15B == 2) {
        fn_800A28EC(e, 0);
    }
    if ((s32)e->flags7A8 < 0) {
        fn_800A402C(e);
    } else {
        if (!(e->flags7A8 & 0x10)) {
            fn_800DD9A0(e, lbl_802178F8);
        }
        fn_800DD4C4(e);
    }
}
