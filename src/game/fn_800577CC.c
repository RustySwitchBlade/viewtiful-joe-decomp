#include "game.h"
#include "game_entity.h"

extern const f32 lbl_801FAAA8[];
extern const f32 lbl_801FAAAC[];
extern void (*lbl_802179A0[])(GameEntity *);
extern u8 lbl_802179D0[];
void fn_800A28EC(GameEntity *e, int a);
void fn_800A402C(GameEntity *e);
void fn_800DD9A0(GameEntity *e, void *a);
void fn_800DD4C4(GameEntity *e);

void fn_800577CC(GameEntity *entity) {
    Game *g = lbl_803381B0;
    u8 state;
    entity->value100 = g->value52478;
    if (g->value52430 == 0) {
        entity->mode15B = 0;
    }
    state = entity->mode15B;
    if (state == 0) {
        if (entity->transform.position.y < *(f32 *)((u8 *)entity + 0x2D4) + lbl_801FAAA8[0]) {
            f32 v = *(f32 *)((u8 *)entity + 0x2D4) + lbl_801FAAA8[0];
            f32 zero;
            entity->transform.position.y = v;
            zero = lbl_801FAAAC[0];
            __asm__ volatile("" ::: "memory");
            *(f32 *)((u8 *)entity + 0x260) = v;
            entity->speed7F0 = zero;
            entity->flags7E8 = state;
            __asm__ volatile("" ::: "memory");
            entity->value7EC = zero;
            entity->state7E7 = state;
        }
        if (!(lbl_803381B0->flagsA80 & 0x2000)) {
            lbl_802179A0[entity->kind90](entity);
        } else {
            entity->state830 = state;
        }
        if (entity->flags7A8 & 1) {
            entity->transform.position.x = lbl_801FAAAC[0];
        }
    } else if (state == 2) {
        fn_800A28EC(entity, 0);
    }
    if ((s32)entity->flags7A8 < 0) {
        fn_800A402C(entity);
    } else {
        if (!(entity->flags7A8 & 0x10)) {
            fn_800DD9A0(entity, lbl_802179D0);
        }
        fn_800DD4C4(entity);
    }
}
