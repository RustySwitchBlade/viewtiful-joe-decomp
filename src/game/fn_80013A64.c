#include "game.h"
#include "game_entity.h"

typedef void (*EntityMoveFn)(GameEntity* entity, int level, f32 distance);
extern EntityMoveFn lbl_80214938[];
int fn_800E36CC(void* object);
void fn_800FE8C0(GameEntity* entity, int a, int b);

void fn_80013A64(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    f32 distance;
    int level;

    if ((s32)lbl_803381B0->flagsAAC < 0 && entity->transform.position.y < player->value28D0 + 50.0f &&
        entity->transform.position.y > player->value28D0 - 50.0f && entity->value1043 == player->value28E5 &&
        entity->value1042 < player->value28E4) {
        fn_800E36CC(entity);
        fn_800FE8C0(entity, 1, 5);
        return;
    }
    if (entity->transform.position.y > entity->referenceY + 20.0f && entity->state7E7 == 0) {
        fn_800FE8C0(entity, 1, 8);
        return;
    }
    distance = entity->transform.position.z - player->transform.position.z;
    if (distance < 0.0f) {
        distance = -distance;
    }
    level = 1;
    if (player->transform.position.y - 101.0f > entity->transform.position.y) {
        level = 0;
    }
    if (player->transform.position.y + 101.0f < entity->transform.position.y) {
        level = 0;
    }
    if (lbl_803381B0->flagsAA8 & 0x40000000) {
        entity->value7C4 = 0.0f;
    }
    if (lbl_803381B0->value5245A != 0) {
        entity->valueA4 = 600.0f;
    }
    lbl_80214938[entity->state92](entity, level, distance);
    if (entity->state92 == 3) {
        entity->value7C4 -= step;
    }
}
