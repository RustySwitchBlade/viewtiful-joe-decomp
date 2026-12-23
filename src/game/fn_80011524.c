#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
void fn_80018CF0(GameEntity* entity, int modeA, int modeB);
GameEntity* fn_8009F3C4(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
void fn_800EA618(void* link, GameEntity* entity, int mode);
int fn_800E36CC(void* object);
void fn_800FE8C0(GameEntity* entity, int a, int b);
f32 fn_800E9358(const GameVec3* a, const GameVec3* b, f32 current, f32 maxStep);

void fn_80011524(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameEntity* child;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 0x40, 0, 1, 4);
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        fn_80018CF0(entity, 1, 1);
        child = fn_8009F3C4(-1, 0x2B707, 0x7E, 1, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, entity->group794);
        if (child != NULL) {
            fn_800EA618((u8*)child + 0x250, entity, -1);
            child->flags7A8 &= ~1;
            child->value78 = 0.45f;
            child->value7C = 0.45f;
            child->scale80 = 0.45f;
        }
        entity->state92++;
    case 1:
        if (fn_800E36CC(entity) != 0) {
            fn_80018CF0(entity, 0, 0);
            fn_800FE8C0(entity, 1, 0x19);
        }
        entity->transform.rotation.y += fn_800E9358(&entity->transform.position, &player->transform.position,
                                                    entity->transform.rotation.y, step * 0.10471976f);
        while (entity->transform.rotation.y >= 3.1415927f) {
            entity->transform.rotation.y -= 6.2831855f;
        }
        while (entity->transform.rotation.y <= -3.1415927f) {
            entity->transform.rotation.y += 6.2831855f;
        }
        break;
    }
}
