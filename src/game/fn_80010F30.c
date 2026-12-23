#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
void fn_800FE8C0(GameEntity* entity, int a, int b);

void fn_80010F30(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 frame = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 0x3B, 0, 0, 4);
        entity->flags8C |= 0x02100000;
        entity->state92++;
    case 1:
        if (fn_800E36CC(entity) != 0) {
            entity->state92++;
        }
        break;
    case 2:
        fn_800E348C(entity, 0x3C, 0, 1, 4);
        entity->state92++;
    case 3:
        fn_800E36CC(entity);
        break;
    }
    if (!(lbl_803381B0->flagsAA8 & 0x40000000)) {
        entity->flags8C = (entity->flags8C & 0xFDEFFFFF) | 0x8000;
        entity->target820.x = player->transform.position.x;
        entity->target820.y = player->transform.position.y + 10.0f;
        entity->target820.z = player->transform.position.z;
        fn_800FE8C0(entity, 2, 3);
    }
    entity->value7EC = frame * 1.8f;
}
