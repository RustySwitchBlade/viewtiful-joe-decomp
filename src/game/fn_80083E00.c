#include "game.h"
#include "game_entity.h"

void fn_800EA618(void *link, GameEntity *entity, int mode);
void fn_800FE8C0(GameEntity *entity, int a, int b);

/* When the entity in unk250 is missing, has bit 0 of flags8C clear, or has kind90 2 or 3 or bytes 1, 2, 6 at 0x90, calls
   fn_800EA618 with a null entity for that link, copies group, angle and limits from the entity, moves to 30 above it and
   goes to state 1. The original reads the entity even when the pointer is null. */
void fn_80083E00(GameEntity *entity) {
    GameEntity *link = (GameEntity *)entity->unk250;

    if (link == NULL || !(link->flags8C & 1) || (link->kind90 >= 2 && link->kind90 <= 3) ||
        (link->kind90 == 1 && link->state91 == 2 && link->state92 == 6)) {
        fn_800EA618(&entity->unk250, NULL, 0);
        entity->flags8C |= 0x840000;
        entity->group794 = link->group794;
        entity->transform.rotation.y = link->transform.rotation.y;
        entity->transform.position.x = link->transform.position.x;
        entity->transform.position.y = link->transform.position.y + 30.000002f;
        entity->transform.position.z = link->transform.position.z;
        *(GameVec3 *)&entity->value25C = entity->transform.position;
        entity->limit2E0 = link->limit2E0;
        entity->referenceY = link->referenceY;
        fn_800FE8C0(entity, 1, 1);
    }
}
