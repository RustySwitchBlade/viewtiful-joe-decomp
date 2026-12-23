#include "game.h"
extern void (*lbl_8021B6C4[])(GameEntity *);
extern const f32 lbl_801FD760[];
void fn_800A28EC(GameEntity *e, int a);
void fn_800A402C(GameEntity *e);
void fn_800DD4C4(GameEntity *e);
void fn_80086334(GameEntity *e) {
    u16 paused;
    u8 mode;
    e->value100 = lbl_803381B0->value52478;
    paused = lbl_803381B0->value52430;
    if (paused == 0) {
        e->mode15B = paused;
    }
    mode = e->mode15B;
    if (mode == 0) {
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            lbl_8021B6C4[e->kind90](e);
        } else {
            e->state830 = mode;
        }
        e->transform.position.x = lbl_801FD760[0];
    } else if (mode == 2) {
        fn_800A28EC(e, 0);
    }
    if ((s32)e->flags7A8 < 0) {
        fn_800A402C(e);
    } else {
        fn_800DD4C4(e);
    }
}
