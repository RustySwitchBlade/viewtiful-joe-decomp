#include "game.h"
#include "game_entity.h"

void fn_801A8D30(GameEntity *, f32);
void fn_800DD9A0(GameEntity *, const void *);

extern u8 lbl_8021F22C[];

/* Sets the entity up: flags, then for state95 0 and 1 its object774 and y rotation, and for the other values the
 * vector at value7AC (a copy of the position) and the x and z rotations. Moves on to kind90 1. */
void fn_800BECAC(GameEntity *entity)
{
    entity->flags7A8 |= 0x20;
    entity->flags7A8 &= ~1;
    entity->flags8C &= ~0x100D700;
    entity->flags8C |= 0x2000;
    entity->flags8C |= 0x10100000;
    if (entity->state95 <= 1) {
        fn_801A8D30(entity, 1.0f);
        entity->object774->position90.x = 1.0f;
        entity->object774->position90.y = 15.0f;
        entity->transform.rotation.y = GAME_PI / 2;
    }
    if (entity->state95 > 1) {
        entity->flags8C &= ~4;
        *(GameVec3 *)&entity->value7AC = entity->transform.position;
        entity->transform.rotation.z = GAME_PI / 2;
        entity->transform.rotation.x = GAME_PI / 2;
    }
    fn_800DD9A0(entity, lbl_8021F22C);
    entity->kind90 = 1;
}
