#include "game.h"
#include "game_entity.h"

void fn_800A1924(GameEntity* entity, const GameVec3* a, const GameVec3* b, int c, int d);
int fn_800A42C4(GameEntity* entity, int a, int b, u32 flags, int c);
int fn_800E36CC(void* object);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);
f32 fn_800E9F74(f32 value, int mode);
void fn_80036B1C(GameEntity* entity);
void fn_800A1B68(GameEntity* entity);
void fn_800FE8C0(GameEntity* entity, int a, int b);

void fn_80038EC4(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    u8 step = entity->state92;
    f32 frame = lbl_803381B0->value52484 * entity->value9EC;
    GameVec3 a;
    GameVec3 b;

    switch (step) {
    case 0:
        entity->timer7DC = 144.0f;
        a.x = 0.0f;
        a.y = 100.0f;
        a.z = 0.0f;
        b.x = 30.0f;
        b.y = 0.0f;
        b.z = 60.0f;
        fn_800A1924(entity, &a, &b, 1, 1);
        fn_800A42C4(entity, 0x73, 0, 1, 0xF);
        entity->state1041 = step;
        entity->flags7A8 |= 0x100;
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, 0.10471976f);
        entity->timer7DC = fn_800E9F74(entity->timer7DC - frame, 2);
        entity->timer9D8 = 60.0f;
        if (entity->timer7DC <= 0.0f) {
            fn_80036B1C(entity);
            fn_800A1B68(entity);
            entity->flags7A8 &= ~0x100;
            fn_800FE8C0(entity, 1, 0);
            entity->state1041 = 1;
        }
        break;
    }
}
