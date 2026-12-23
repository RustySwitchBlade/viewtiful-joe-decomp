#include "game.h"

void fn_800E9AD8(GameEntity* entity, const GameVec3* delta, int update) {
    Game* game;
    if (entity->unk250 == 0) {
        if (entity == &lbl_802C6280 && (entity->flags8C & 0x02000000)) return;
        if (entity->transform.position.y <= entity->referenceY + 25.0f) {
            entity->position184.x += delta->x;
            entity->position184.y += delta->y;
            entity->position184.z += delta->z;
            entity->transform.position.x += delta->x;
            entity->transform.position.y += delta->y;
            entity->transform.position.z += delta->z;
            entity->referenceY += delta->y;
        }
        entity->value1B8 += delta->y;
        entity->value260 += delta->y;
    }
    if (entity == &lbl_802C6280 && update == 1) {
        game = lbl_803381B0;
        game->position19E8.y += delta->y;
        game->position1AB8.y += delta->y;
        if (!(entity->flags174 & 0x21)) {
            game->position19E8.x += delta->x;
            game->position19E8.z += delta->z;
            game->position1AB8.x += delta->x;
            game->position1AB8.z += delta->z;
        }
    }
}
