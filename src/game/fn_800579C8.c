#include "game.h"
#include "game_entity.h"

extern const f32 lbl_801FAAB4[];
extern const f32 lbl_801FAAB8[];
s32 fn_800FE8C0(GameEntity*, int, int);

void fn_800579C8(GameEntity* e) {
    f32 dt = lbl_803381B0->value52484;
    switch (e->state92) {
    case 0:
        e->state92++;
        e->valueA4 = lbl_801FAAB4[0];
    case 1:
        e->valueA4 += dt;
        if ((e->valueA4 >= lbl_801FAAB8[0])) {
            fn_800FE8C0(e, 1, 1);
        }
        break;
    }
}
