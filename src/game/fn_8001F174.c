#include "game_entity.h"

typedef void (*EntityStateFn)(GameEntity* entity);
extern EntityStateFn lbl_80214DC4[];
int fn_800A214C(GameEntity* entity, int a);
void fn_80022EF0(GameEntity* entity);

/* Picks a camera/target point from where the player is in the stage */
void fn_8001F174(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;

    if (fn_800A214C(entity, 5) <= 0) {
        fn_80022EF0(entity);
    }
    entity->flag7D5 = 1;
    *(GameVec3*)&entity->value7C4 = player->transform.position;
    if (entity->transform.position.y < -2200.0f) {
        if (player->transform.position.z < 2000.0f) {
            entity->value7C8 = -2000.0f;
            entity->value7CC = 1550.0f;
        } else if (player->transform.position.z < 3000.0f) {
            entity->value7C8 = -2000.0f;
            entity->value7CC = 2500.0f;
        } else {
            entity->value7C8 = -2000.0f;
            entity->value7CC = 4000.0f;
        }
    } else if (player->transform.position.z >= -2000.0f && player->transform.position.z <= 4500.0f &&
               player->referenceY <= -2400.0f && player->transform.position.y < -1700.0f) {
        entity->flag7D5 = 0;
        if (player->transform.position.z >= 1600.0f) {
            entity->value7C8 = -1400.0f;
        } else if (player->transform.position.z >= 600.0f) {
            entity->value7C8 = -1800.0f;
        } else {
            entity->value7C8 = -2000.0f;
        }
    }
    lbl_80214DC4[entity->state91](entity);
}
