#include "game.h"
#include "game_entity.h"

int fn_800A42C4(GameEntity* entity, int a, int b, u32 flags, int c);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E36CC(void* object);
void* fn_80129D10(int a, int b);
u32 fn_8019D630(void);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);

/* Knocked back away from target820, then lands and gets up */
void fn_80036BBC(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484 * entity->value9EC;

    switch (entity->state93) {
    case 0:
        entity->flags8C |= 0x9000;
        fn_800A42C4(entity, 0x45, 0, 4, 1);
        if (entity->transform.position.z >= entity->target820.z) {
            entity->angle2EC = 3.1415927f;
        } else {
            entity->angle2EC = 0.0f;
        }
        entity->flags7E8 = 0x80000100;
        entity->value7EC = 13.0f;
        entity->flags7A8 |= 0x10;
        entity->speed7F0 = 0.0f;
        entity->state7E7 = 1;
        entity->value7B4 = -12.0f;
        fn_80129E1C(entity, 0x15, 1);
        entity->state93++;
    case 1:
        entity->value7EC += step * 0.9f;
        if (fn_800E36CC(entity) == 0) {
            break;
        }
        goto next;
    case 2:
        fn_800A42C4(entity, 0x46, 0, 4, 1);
        entity->state93++;
    case 3:
        fn_800E36CC(entity);
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0) {
        next:
            entity->state93++;
        }
        break;
    case 4:
        fn_80129D10(0, 0x4B);
        fn_800A42C4(entity, 0x38, 0, 4, 1);
        entity->state93++;
    case 5:
        if (fn_800E36CC(entity) != 0) {
            entity->timerAC = (int)(fn_8019D630() & 7);
            entity->state93++;
        }
        break;
    case 6:
        break;
    }
    entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, step * 1.2566371f);
    while (entity->transform.rotation.y >= 3.1415927f) {
        entity->transform.rotation.y -= 6.2831855f;
    }
    while (entity->transform.rotation.y <= -3.1415927f) {
        entity->transform.rotation.y += 6.2831855f;
    }
    if ((entity->value7B4 += step * 0.2f) > 0.0f) {
        entity->value7B4 = 0.0f;
    }
    fn_800FE808(entity, entity->value7B4 * step, entity->angle2EC);
}
