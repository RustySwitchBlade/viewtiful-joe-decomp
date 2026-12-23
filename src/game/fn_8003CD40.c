#include "game.h"
#include "game_entity.h"

int fn_8004D6D4(GameEntity* entity, u32 a, int b, int c, int d);
void fn_80036B1C(GameEntity* entity);
int fn_800E36CC(void* object);
void fn_800FE8C0(GameEntity* entity, int a, int b);

void fn_8003CD40(GameEntity* entity) {
    u8 step = entity->state92;
    f32 frame = lbl_803381B0->value52484;

    switch (step) {
    case 0:
        fn_8004D6D4(entity, 0x80000006, 0, 1, 3);
        if (entity->state1041 == 1) {
            fn_80036B1C(entity);
        }
        entity->flags8C |= 0x9000;
        entity->flags7A8 &= ~0x10;
        entity->state830 = step;
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        entity->state92++;
    case 1:
        entity->timer7E0 = 60.0f;
    case 2:
        fn_800E36CC(entity);
        entity->value7EC = frame * 1.8f;
        if (lbl_803381B0->flagsAA4 & 0x01000000) {
            entity->state92 = 1;
            entity->timer7E0 = 60.0f;
        } else {
            entity->state92 = 2;
        }
        if ((entity->timer7E0 -= frame) <= 0.0f || entity->state1041 == 1) {
            fn_800FE8C0(entity, 1, 0);
        }
        break;
    }
}
