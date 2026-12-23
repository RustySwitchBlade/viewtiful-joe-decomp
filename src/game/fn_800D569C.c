#include "game.h"

extern void fn_800D640C(GameEntity *);

void fn_800D569C(GameEntity *e) {
    fn_800D640C(e);
    *(u16 *)((u8 *)lbl_803381B0 + 0xAF6) = 0;
    switch (e->state93) {
    case 0:
        e->kind90 = 1;
        break;
    case 1:
        e->kind90 = 2;
        break;
    case 2:
        e->kind90 = 3;
        break;
    }
}
