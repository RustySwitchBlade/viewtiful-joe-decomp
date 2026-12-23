#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_800A1924(GameEntity* entity, const GameVec3* a, const GameVec3* b, int c, int d);
int fn_800E36CC(void* object);
void fn_800A1B68(GameEntity* entity);
int fn_8019D630(void);
void fn_8001EB18(GameEntity* entity, int mode);

void fn_8001CD14(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484;
    GameVec3 a;
    GameVec3 b;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 0xF, 0, 1, 6);
        fn_80129E1C(entity, 9, 1);
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        a.x = 0.0f;
        a.y = 140.0f;
        a.z = 0.0f;
        b.x = 60.0f;
        b.y = 0.0f;
        b.z = 110.0f;
        fn_800A1924(entity, &a, &b, 3, 0);
        entity->toggle7D2 = 0;
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        entity->transform.rotation.y += frame * 0.034906585f;
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        if ((entity->timer7DC -= frame) < 0.0f) {
            fn_800A1B68(entity);
            entity->timer7DC = 0.0f;
            entity->flags7A8 &= ~0x100;
            switch (fn_8019D630() & 3) {
            case 0:
                fn_80129E1C(entity, 0x38, 1);
                break;
            case 1:
                fn_80129E1C(entity, 0x39, 1);
                break;
            case 2:
                fn_80129E1C(entity, 0x3A, 1);
                break;
            case 3:
                fn_80129E1C(entity, 0x39, 1);
                break;
            }
            fn_8001EB18(entity, 7);
        }
        break;
    }
}
