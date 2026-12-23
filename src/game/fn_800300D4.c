#include "game.h"
#include "game_entity.h"

extern u8 lbl_80215FCC[];
extern f32 lbl_802158B8[];
void fn_8002DDA0(GameEntity* entity, int a, int b);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
f32 fn_80032CF8(GameEntity* entity);
int fn_800E36CC(void* object);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_800324C0(GameEntity* entity, int a, int index);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_80031868(GameEntity* entity, f32 value);

void fn_800300D4(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484;
    u8 step;

    if (entity->transform.position.y < 550.0f) {
        fn_8002DDA0(entity, 1, 2);
        return;
    }
    step = entity->state92;
    switch (step) {
    case 0:
        fn_800E348C(entity, 9, 0, 0, 4);
        entity->value796 = step;
        entity->angle2EC = fn_80032CF8(entity) > 0.0f ? 1.5707964f : -1.5707964f;
        entity->valueA4 = 0.0f;
        entity->index9C = 0;
        entity->state92 = 1;
    case 1:
        fn_800E36CC(entity);
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        entity->valueA4 += frame;
        if (entity->value796 == 0) {
            fn_800DD9A0(entity, lbl_80215FCC);
        }
        if (entity->valueA4 > lbl_802158B8[entity->index9C]) {
            fn_800324C0(entity, 0, entity->index9C);
            fn_80129E1C(entity, 0x23, 1);
            fn_80031868(entity, 0.0f);
            entity->index9C++;
        }
        if (entity->flags174 & 0x10000) {
            entity->value9E0 = 0.0f;
            fn_8002DDA0(entity, 1, 0);
        }
        break;
    }
}
