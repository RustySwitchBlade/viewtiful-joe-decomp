#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
void fn_800FE808(GameEntity* entity, f32 speed, f32 angle);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);

void fn_8007D540(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;

    switch (entity->state93) {
    case 0:
        fn_800E348C(entity, 3, 0, 0x14, 4);
        entity->state7E7 = 1;
        entity->value7EC = 12.5f;
        entity->speed7F0 = 3.5f;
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
        entity->state93++;
    case 1:
        fn_800E36CC(entity);
        fn_800FE808(entity, entity->speed7F0 * step, entity->transform.rotation.y);
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0 &&
            entity->value7EC <= 0.0f) {
            fn_800FE8D8(entity, 1, 1, 0, 0);
            break;
        }
        entity->value7EC += step * (entity->value7EC > 0.0f ? 1.4f : 0.7f);
        break;
    }
}
