#include "game.h"
extern void (*lbl_8021A218[])(GameEntity *);
extern u8 lbl_8021A250[];
extern const f32 lbl_801FCA28[];
void fn_800A28EC(GameEntity *e, int a);
void fn_800A402C(GameEntity *e);
void fn_800DD9A0(GameEntity *e, void *a);
void fn_800DD4C4(GameEntity *e);
void fn_800770D0(GameEntity *e) {
    u16 paused;
    u8 mode;
    e->value100 = lbl_803381B0->value52478;
    paused = lbl_803381B0->value52430;
    if (paused == 0) {
        e->mode15B = paused;
    }
    mode = e->mode15B;
    if (mode == 0) {
        if (e->transform.position.y > e->limit2E0) {
            e->value260 = e->limit2E0;
            e->transform.position.y = e->limit2E0;
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            lbl_8021A218[e->kind90](e);
        } else {
            e->state830 = mode;
        }
        e->transform.position.x = lbl_801FCA28[0];
    } else if (mode == 2) {
        fn_800A28EC(e, 0);
    }
    if ((s32)e->flags7A8 < 0) {
        fn_800A402C(e);
    } else {
        if (!(e->flags7A8 & 0x10)) {
            fn_800DD9A0(e, lbl_8021A250);
        }
        fn_800DD4C4(e);
    }
}
