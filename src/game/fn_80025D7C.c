#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E36CC(void* object);
void fn_800E9668(GameTransform* transform, const GameVec3* offset);
void fn_800FE8C0(GameEntity* entity, int a, int b);

void fn_80025D7C(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    u8 step = entity->state92;
    f32 frame = lbl_803381B0->value52484;

    switch (step) {
    case 0:
        fn_800E348C(entity, 0xC, 0, 0x410, 4);
        fn_80129E1C(entity, 0x12, 0);
        entity->flags8C |= 0x02000000;
        entity->value796 = step;
        entity->value7CC = 0.0f;
        entity->state92++;
    case 1:
        if (fn_800E36CC(entity) != 0) {
        next:
            entity->state92++;
        }
        fn_800E9668(&entity->transform, &entity->offset268);
        break;
    case 2:
        fn_800E348C(entity, 0xD, 0, 0x411, 0);
        fn_80129E1C(entity, 0x13, 0);
        entity->state92++;
    case 3:
        if (fn_800E36CC(entity) != 0) {
            fn_80129E1C(entity, 0x13, 0);
            if (player->value10E0 <= 0) {
                goto next;
            }
            entity->state92 = 2;
            if (*(s16*)&lbl_803381B0->resetArea[4] <= 0) {
                entity->state92 = 4;
            }
        }
        fn_800E9668(&entity->transform, &entity->offset268);
        break;
    case 4:
        fn_800E348C(entity, 0xE, 0, 0x410, 4);
        fn_80129E1C(entity, 0x14, 0);
        entity->state92++;
    case 5:
        if (fn_800E36CC(entity) != 0) {
            entity->flags8C &= ~0x02000000;
            fn_800FE8C0(entity, 1, 0);
        }
        fn_800E9668(&entity->transform, &entity->offset268);
        break;
    }
    entity->value7EC = frame * 1.8f;
    if ((*(u32*)&player->kind90 & 0xFFFF0000) != 0x02050000) {
        fn_800FE8C0(entity, 1, 0);
    }
}
