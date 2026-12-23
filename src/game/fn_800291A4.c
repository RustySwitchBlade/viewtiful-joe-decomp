#include "game.h"
#include "game_entity.h"

int fn_80028A14(GameEntity* entity);
void fn_8002DBE0(GameEntity* entity, int a, int b);
int fn_800A42C4(GameEntity* entity, int a, int b, u32 flags, int c);
f32 fn_8019D6A4(void);
f32 fn_80032E28(GameEntity* entity);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
int fn_800E36CC(void* object);
void fn_80028AD4(GameEntity* entity);
int fn_800A1C74(int a, int b, int c);

void fn_800291A4(GameEntity* entity) {
    u8 step = entity->state92;
    f32 frame = lbl_803381B0->value52484;

    entity->valueA4 -= frame;
    switch (step) {
    case 0:
        entity->state830 = step;
        if (fn_80028A14(entity) != 0) {
            break;
        }
        fn_8002DBE0(entity, 0, 0);
        entity->flags8C |= 0x9000;
        entity->flags7A8 &= ~0x10;
        fn_800A42C4(entity, 0, 0, 0x80000001, 8);
        entity->valueA4 = fn_8019D6A4() * 30.0f + 42.0f;
        entity->state92++;
    case 1:
        entity->angle2EC = fn_80032E28(entity);
        entity->transform.rotation.y += fn_800E93E8(entity->transform.rotation.y, entity->angle2EC, frame * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        fn_800E36CC(entity);
        if (entity->state91 == 0) {
            if (entity->valueA4 < 0.0f) {
                fn_80028AD4(entity);
            }
        } else {
            if (fn_800A1C74(0, 0xA4, 1) == 0) {
                *(u32*)&entity->valueA1C &= ~1;
            }
            if (!(*(u32*)&entity->valueA1C & 1)) {
                fn_80028AD4(entity);
            }
        }
        break;
    }
}
