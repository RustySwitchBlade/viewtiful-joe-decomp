#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
void fn_8004EEA4(GameEntity* entity, int a);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_8002DDA0(GameEntity* entity, int a, int b);
u32 fn_8019D630(void);
f32 fn_80032E28(GameEntity* entity);
int fn_800E36CC(void* object);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);

void fn_80030830(GameEntity* entity) {
    u8 step = entity->state92;
    f32 frame = lbl_803381B0->value52484;
    GameVec3 v;

    entity->value2E8 = 50.0f;
    switch (step) {
    case 0:
        fn_800E348C(entity, 4, 0, 0, 2);
        if (entity->value9DC <= 0.0f) {
            fn_8004EEA4(entity, 0);
            entity->flags17C &= ~0x04000000;
            fn_80129E1C(entity, 0x2F, 1);
            entity->value1050 = step;
            entity->flags9B6 &= ~2;
            entity->state1041 = 0;
            entity->flags7A8 &= ~0x10;
            fn_8002DDA0(entity, 1, 0);
        } else {
            v.x = entity->transform.position.x;
            v.y = entity->transform.position.y + 200.0f;
            v.z = entity->transform.position.z;
            fn_80129E1C(entity, (u8)(fn_8019D630() % 5) + 0xC, 0);
            fn_80129E1C(entity, 0x27, 1);
            entity->value1050 = 60;
            entity->state1041 = 1;
        }
        entity->angle2EC = fn_80032E28(entity);
        entity->state92 = 1;
        entity->valueA4 = 0.0f;
        fn_800E36CC(entity);
        break;
    case 1:
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 12.0f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        entity->valueA4 += frame;
        fn_800E36CC(entity);
        if (entity->valueA4 > 25.0f) {
            entity->value9E0 = 0.0f;
            fn_8002DDA0(entity, 1, 0);
        }
        break;
    }
}
