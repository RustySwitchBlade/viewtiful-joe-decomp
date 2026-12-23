#include "game.h"
#include "game_entity.h"

void fn_800A5E70(GameEntity *e) {
    e->valueA4 += lbl_803381B0->value52484;
    if (lbl_803381B0->flagsAA4 & 0x40000000) {
        e->flags8C &= ~4;
    } else {
        e->flags8C |= 4;
    }
    switch (e->state92) {
    case 0:
        e->alpha277 = 60;
        e->state92++;
        break;
    case 1:
        if (e->alpha277 < 10) {
            e->alpha277 = 0;
            e->state92++;
        } else {
            e->alpha277 -= 10;
        }
        break;
    case 2:
        e->flags7A8 |= 0x80000000;
        break;
    }
}
