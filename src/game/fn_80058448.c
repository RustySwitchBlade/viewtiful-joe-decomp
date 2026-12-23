#include "game.h"
#include "game_entity.h"

extern const f32 lbl_801FAB40[];
extern const f32 lbl_801FAB44[];
extern const f32 lbl_801FAB48[];
extern const f32 lbl_801FAB4C[];
extern const f32 lbl_801FAB50[];
extern const f32 lbl_801FAB54[];
extern const f32 lbl_801FAB58[];
void fn_800F89C4(GameMatrix m, GameVec3 v);
void PSMTXMultVec(GameMatrix m, const GameVec3* in, GameVec3* out);
void fn_800FE8C0(GameEntity* entity, int a, int b);

void fn_80058448(GameEntity* entity) {
    GameVec3 step;
    GameVec3 angles;
    GameMatrix matrix;
    f32 dt = lbl_803381B0->value52484;
    switch (entity->state92) {
    case 0: {
        f32 f;
        if (entity->state95 == 0) {
            f = lbl_801FAB40[0];
        } else if (entity->state95 == 1) {
            f = lbl_801FAB44[0];
        } else {
            f = lbl_801FAB48[0];
        }
        entity->value7AC = f;
        __asm__ volatile("" ::: "memory");
        entity->value7B4 = lbl_801FAB4C[0];
        entity->state95 = 0;
        entity->valueA4 = lbl_801FAB50[0];
        entity->state92++;
    }
    case 1:
        step.x = lbl_801FAB50[0];
        step.z = entity->value7B4 * dt;
        step.y = lbl_801FAB50[0];
        entity->value7B4 -= dt;
        if (entity->value7B4 < lbl_801FAB50[0]) {
            entity->value7B4 = lbl_801FAB54[0];
        }
        angles.x = entity->value7AC;
        angles.y = lbl_801FAB50[0];
        angles.z = lbl_801FAB50[0];
        fn_800F89C4(matrix, angles);
        PSMTXMultVec(matrix, &step, &step);
        entity->transform.position.x += step.x;
        entity->transform.position.y += step.y;
        entity->transform.position.z += step.z;
        entity->valueA4 += dt;
        if (entity->valueA4 >= lbl_801FAB58[0]) {
            entity->flags8C |= 0x8000;
            fn_800FE8C0(entity, 1, 1);
        }
        break;
    }
}
