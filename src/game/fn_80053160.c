#include "game.h"
extern const f32 lbl_801FA6B8[];
extern void (*lbl_8021773C[])(GameEntity *);
extern u8 lbl_802177A0[];
void fn_800A28EC(GameEntity *e, int a);
void fn_800A402C(GameEntity *e);
void fn_800DD9A0(GameEntity *e, void *a);
void fn_800DD4C4(GameEntity *e);
void fn_80053160(GameEntity *e) {
    u8 state;
    u32 w;
    Game *g = lbl_803381B0;
    *(f32 *)((u8 *)e + 0x100) = g->value52478;
    if (g->value52430 == 0) {
        *((u8 *)e + 0x15B) = 0;
    }
    state = *((u8 *)e + 0x15B);
    if (state == 0) {
        if ((*(u32 *)((u8 *)e + 0x90) & 0xFFFF0000) != 0x01040000) {
            e->flags7A8 &= ~0x40;
        }
        if (e->transform.position.y < *(f32 *)((u8 *)e + 0x2D4)
            && (!(e->flags7A8 & 0x40) || (*(u32 *)((u8 *)e + 0x2FC) & 0xFF000000) != 0x7F000000)) {
            w = *(u32 *)((u8 *)e + 0x90);
            if ((w & 0xFFFF0000) != 0x01050000 && (w & 0xFF00FF00) != 0x03000000) {
                f32 y = *(f32 *)((u8 *)e + 0x2D4);
                f32 zero = lbl_801FA6B8[0];
                e->transform.position.y = y;
                e->state7E7 = state;
                e->speed7F0 = zero;
                __asm__ volatile("" ::: "memory");
                *(f32 *)((u8 *)e + 0x260) = y;
                e->flags7E8 = state;
                e->value7EC = zero;
            }
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            lbl_8021773C[e->kind90](e);
        } else {
            e->state830 = 0;
        }
        if (!(lbl_803381B0->flagsA70 & 0x08000000) && (e->flags7A8 & 1)) {
            e->transform.position.x = lbl_801FA6B8[0];
        }
    } else if (state == 2) {
        fn_800A28EC(e, 0);
    }
    if ((s32)e->flags7A8 < 0) {
        fn_800A402C(e);
    } else {
        if (!(e->flags7A8 & 0x10)) {
            fn_800DD9A0(e, lbl_802177A0);
        }
        fn_800DD4C4(e);
    }
}
