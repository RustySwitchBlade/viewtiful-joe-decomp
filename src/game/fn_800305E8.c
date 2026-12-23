#include "game.h"
#include "game_entity.h"

void fn_8002DDA0(GameEntity* entity, int a, int b);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E36CC(void* object);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
u32 fn_8019D630(void);
void fn_800324C0(GameEntity* entity, int a, int index);
void fn_80031868(GameEntity* entity, f32 value);

void fn_800305E8(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484;

    if (entity->transform.position.y < 550.0f) {
        fn_8002DDA0(entity, 1, 2);
        return;
    }
    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 9, 0, 0, 4);
        entity->state92 = 1;
        entity->valueA4 = 0.0f;
        fn_80129E1C(entity, 0x11, 1);
        fn_800E36CC(entity);
        break;
    case 1:
        fn_800E36CC(entity);
        entity->valueA4 += frame;
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y,
                                                    entity->transform.rotation.y < 0.0f ? -3.1415927f : 3.1415927f,
                                                    frame * 24.0f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if (entity->valueA4 >= 96.0f) {
            fn_80129E1C(entity, 0x12, 1);
            fn_800324C0(entity, 2, (u8)(fn_8019D630() % 6));
            fn_80031868(entity, 0.0f);
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 2:
        fn_800E36CC(entity);
        entity->valueA4 += frame;
        if (entity->flags174 & 0x10000) {
            fn_8002DDA0(entity, 1, 0);
        }
        break;
    }
}
