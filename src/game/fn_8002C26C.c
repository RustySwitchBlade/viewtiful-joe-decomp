#include "game.h"
#include "game_entity.h"

f32 fn_80032E28(GameEntity* entity);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
int fn_800A42C4(GameEntity* entity, int a, int b, u32 flags, int c);
int fn_80129E1C(GameEntity* entity, int sound, int b);
u32 fn_8019D630(void);
int fn_800E36CC(void* object);
void fn_800FE8C0(GameEntity* entity, int a, int b);
f32 fn_80032DE0(GameEntity* entity);

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

void fn_8002C26C(GameEntity* entity) {
    switch (entity->state92) {
    case 0:
        entity->angle2EC = fn_80032E28(entity);
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, 3.1415927f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800A42C4(entity, 0xA, 0, 0x10, 0);
        fn_80129E1C(entity, (fn_8019D630() & 3) + 0xE, 0);
        entity->state830 = 0;
        if (lbl_803381B0->flagsAA4 & 0x08000000) {
            entity->countFB4 = entity->countFB4 + 1;
        } else {
            entity->countFB4 = entity->countFB4 + 2;
        }
        if (entity->countFB4 > 9) {
            entity->countFB4 = 0;
            fn_800FE8C0(entity, 1, 0x15);
            break;
        }
        entity->state92++;
    case 1:
        if (fn_800E36CC(entity) != 0) {
            entity->state830 = 0;
            if (entity->valueFAC <= 0) {
                fn_800FE8C0(entity, 3, 0);
            } else if (ABS(fn_80032DE0(entity)) < 200.0f) {
                fn_800FE8C0(entity, 1, 0xC);
            } else {
                fn_800FE8C0(entity, 1, 1);
            }
        }
        break;
    }
}
