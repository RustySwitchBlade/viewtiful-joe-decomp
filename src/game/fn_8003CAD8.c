#include "game_entity.h"

void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);

void fn_8003CAD8(GameEntity* entity) {
    GameEntity* player = &lbl_802C6280;
    f32 y = entity->transform.position.y;

    if (player->transform.position.y >= y + 100.0f) {
        if (entity->heightA94 > y && entity->heightA94 < entity->limit2E0
            && entity->heightA94 == player->referenceY) {
            fn_800FE8D8(entity, 1, 1, 4, 0);
        } else if (entity->heightA50 > entity->transform.position.y
                   && entity->heightA50 < entity->limit2E0
                   && entity->heightA50 != entity->referenceY
                   && entity->heightA50 > entity->referenceY + 150.0f
                   && entity->referenceY + 60.0f < player->referenceY) {
            fn_800FE8D8(entity, 1, 1, 3, 0);
        }
    } else if (player->transform.position.y <= y - 100.0f) {
        if ((entity->flags2FC & 0xFF000000) == 0x7F000000) {
            fn_800FE8C0(entity, 1, 13);
        }
    }
}
