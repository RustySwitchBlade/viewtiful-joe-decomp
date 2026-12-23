#include "game.h"
#include "game_entity.h"

extern u8 lbl_80215FCC[];
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_8002DDA0(GameEntity* entity, int a, int b);

void fn_800302F8(GameEntity* entity) {
    u8 step = entity->state92;
    f32 frame = lbl_803381B0->value52484;

    switch (step) {
    case 0:
        fn_800E348C(entity, 7, 0, 0, 4);
        entity->value796 = step;
        entity->valueA4 = 0.0f;
        entity->state92 = 1;
    case 1:
        fn_800E36CC(entity);
        entity->valueA4 += frame;
        if (entity->valueA4 >= 31.0f && entity->valueA4 <= 45.0f && entity->value796 == 0) {
            fn_800DD9A0(entity, lbl_80215FCC);
        }
        if (entity->flags174 & 0x10000) {
            entity->value9E0 = 0.0f;
            entity->transform.rotation.y += 3.1415927f;
            while (entity->transform.rotation.y >= 3.1415927f) {
                entity->transform.rotation.y -= 6.2831855f;
            }
            while (entity->transform.rotation.y <= -3.1415927f) {
                entity->transform.rotation.y += 6.2831855f;
            }
            entity->flags8C |= 0x800000;
            fn_800E348C(entity, 0, 0, 0x80000001, 0);
            fn_8002DDA0(entity, 1, 0);
        }
        break;
    }
}
