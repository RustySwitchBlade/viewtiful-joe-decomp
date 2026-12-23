#include "game.h"

s32 fn_80005378(s32, s32, f32);
f32 fn_8019D704(void);

/* The entity's own fields from 0x7AC. */
#define STEP7AC(entity) (*(GameVec3 *)&(entity)->value7AC)

/* Moves the entity by state91 and state92. State 1 keeps its position in the vector at 0x7AC and then sets x and z to
   the kept values plus 8 times what fn_8019D704 returns; state 2 sets that vector to a thirtieth of the way to a point 25, 25, -50 from the Game's position19E8
   and then adds it on every call. */
void fn_80142A3C(GameEntity *entity) {
    switch (entity->state91) {
    case 0:
        break;
    case 1:
        switch (entity->state92) {
        case 0:
            STEP7AC(entity) = entity->transform.position;
            entity->state92++;
            break;
        case 1:
            entity->transform.position.z = entity->value7B4 + fn_8019D704() * 8.0f;
            entity->transform.position.x = entity->value7AC + fn_8019D704() * 8.0f;
            break;
        }
        break;
    case 2:
        switch (entity->state92) {
        case 0:
            entity->value7AC = lbl_803381B0->position19E8.x + 25.0f - entity->transform.position.x;
            entity->angle7B0 = lbl_803381B0->position19E8.y + 25.0f - entity->transform.position.y;
            entity->value7B4 = lbl_803381B0->position19E8.z - 50.0f - entity->transform.position.z;
            entity->value7AC /= 30.0f;
            entity->angle7B0 /= 30.0f;
            entity->value7B4 /= 30.0f;
            fn_80005378(2, 5, 20.0f);
            entity->state92++;
            break;
        case 1:
            entity->transform.rotation.z -= 0.43633232f;
            entity->transform.position.x += entity->value7AC;
            entity->transform.position.y += entity->angle7B0;
            entity->transform.position.z += entity->value7B4;
            break;
        }
        break;
    }
}
