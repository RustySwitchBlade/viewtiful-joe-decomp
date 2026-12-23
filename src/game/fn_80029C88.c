#include "game.h"
#include "game_entity.h"

int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
void fn_800A1924(GameEntity* entity, const GameVec3* a, const GameVec3* b, int c, int d);
f32 fn_8019D6A4(void);
f32 fn_80032E28(GameEntity* entity);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
int fn_800E36CC(void* object);
void fn_800A1B68(GameEntity* entity);
f32 fn_80032DE0(GameEntity* entity);
void fn_800FE8C0(GameEntity* entity, int a, int b);

void fn_80029C88(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484;
    GameVec3 a;
    GameVec3 b;

    entity->valueA4 -= frame;
    switch (entity->state92) {
    case 0:
        if (entity->state91 == 0x10) {
            fn_800A42C4(entity, 0, 0, 0x80000001, 8);
        } else {
            a.x = 0.0f;
            a.y = 0.0f;
            a.z = 0.0f;
            b.x = 50.0f;
            b.y = 0.0f;
            b.z = 60.0f;
            entity->timer7DC = 3.0f;
            fn_800A1924(entity, &a, &b, 4, 1);
            fn_800A42C4(entity, 0x80000020, 0, 0x80000001, 8);
        }
        entity->valueA4 = fn_8019D6A4() * 10.0f + 120.0f;
        entity->angle2EC = fn_80032E28(entity);
        entity->state92++;
    case 1:
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 0.34906584f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800E36CC(entity);
        if (entity->valueA4 < 0.0f) {
            entity->timer7DC = 0.0f;
            fn_800A1B68(entity);
            if (fn_80032DE0(entity) < 800.0f) {
                fn_800FE8C0(entity, 1, 1);
            } else if (entity->flagsA24 & 0x10) {
                fn_800FE8C0(entity, 1, 1);
                entity->flagsA24 &= ~0x10;
            } else {
                entity->flagsA24 |= 0x10;
                fn_800FE8C0(entity, 1, 0xF);
            }
        }
        break;
    }
}
