#include "game.h"
#include "game_entity.h"

extern f32 lbl_8033814C;
extern void (*lbl_8021C454[])(GameEntity *);
extern u8 lbl_8021C3E4[];
void fn_800A28EC(GameEntity *, int);
int fn_8019CAC0(void *);
void fn_800A402C(GameEntity *);
void fn_80094784(GameEntity *);
void fn_800A3E60(GameEntity *, void *, int);
void fn_800A3EB0(GameEntity *);
void fn_800DD4C4(GameEntity *);

void fn_800944DC(GameEntity *e) {
    lbl_8033814C = lbl_803381B0->value52484;
    if (lbl_803381B0->value52430 == 0) {
        e->mode15B = 0;
    }
    if (e->mode15B == 0) {
        lbl_8021C454[e->kind90](e);
    } else if (e->mode15B == 2) {
        fn_800A28EC(e, 0);
    }
    fn_80094784(e);
    if ((s32)e->flags7A8 < 0) {
        if (*(void **)((u8 *)e + 0xFE0) != 0) {
            fn_8019CAC0(*(void **)((u8 *)e + 0xFE0));
        }
        fn_800A402C(e);
    } else {
        fn_800A3E60(e, lbl_8021C3E4, 1);
        fn_800A3EB0(e);
        fn_800DD4C4(e);
    }
}
