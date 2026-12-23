#include "game.h"
#include "game_entity.h"

s32 fn_800FE8C0(GameEntity*, s32, s32);

void fn_800A686C(GameEntity *e) {
    e->valueA4 += lbl_803381B0->value52484;
    switch (e->state92) {
    case 0:
        e->alpha277 = 10;
        e->state92++;
        break;
    case 1:
        if (e->alpha277 > 240) {
            e->alpha277 = 255;
            e->flags8C &= ~0x10;
            e->flags8C &= ~0x1000;
            e->flags7A8 &= ~0x10;
            fn_800FE8C0(e, 1, 0);
        } else {
            e->alpha277 += 3;
        }
        break;
    }
}
