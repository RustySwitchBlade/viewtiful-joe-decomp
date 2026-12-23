#include "game.h"
#include "game_entity.h"

int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E36CC(void* object);
void* fn_80129D10(int a, int b);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);

void fn_80037C24(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484 * entity->value9EC;
    u32 anim;

    switch (entity->state93) {
    case 0:
        anim = 0x80000002;
        if (entity->state94 == 6) {
            anim = 4;
        }
        fn_800A42C4(entity, anim, 0, 0x10, 4);
        entity->state7E7 = 1;
        entity->value7EC = 16.0f;
        entity->speed7F0 = 2.5f;
        entity->flags7E8 = 0x80000101;
        if (entity->transform.rotation.y <= 1.5707964f) {
            entity->flags7E8 = 0x82000101;
        } else {
            entity->flags7E8 = 0x81000101;
        }
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        if (entity->state94 == 6) {
            fn_80129E1C(entity, 3, 1);
        } else {
            fn_80129E1C(entity, 8, 1);
        }
        fn_80129E1C(entity, 0x29, 1);
        entity->state93++;
        break;
    case 1:
        fn_800E36CC(entity);
        if (entity->value7EC > 0.0f) {
            entity->value7EC += step * 1.55f;
        } else {
            entity->state93++;
        }
        break;
    case 2:
        anim = 0x80000003;
        if (entity->state94 == 6) {
            anim = 5;
        }
        fn_800A42C4(entity, anim, 0, 0x10, 4);
        entity->state93++;
    case 3:
        fn_800E36CC(entity);
        entity->value7EC += step * 1.4f;
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0) {
            fn_80129D10(0, 0x5A);
            fn_800FE8D8(entity, 1, 1, 0, 0);
        }
        break;
    }
    fn_800FE808(entity, entity->speed7F0 * step, entity->transform.rotation.y);
}
