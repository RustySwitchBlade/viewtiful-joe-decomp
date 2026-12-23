#include "game_entity.h"

void fn_800FE8D8(GameEntity *entity, int a, int b, int c, int d);

/* Compares the entity's heights and position with the player's and sets the entity's bytes 0x90..0x93 when a
   case applies. Returns 1 if it set them, else 0. The callers pass a second argument, which is not used. */
int fn_800811B0(GameEntity *entity, int unused) {
    GameEntity *player = &lbl_802C6280;
    f32 height;

    height = entity->valueAD8;
    if (height <= entity->referenceY + 110.0f && height >= entity->referenceY + 50.0f) {
        if (entity->transform.rotation.y < 1.5707964f) {
            if (player->transform.position.z > entity->transform.position.z) {
                fn_800FE8D8(entity, 1, 1, 4, 0);
                return 1;
            }
        } else {
            if (player->transform.position.z < entity->transform.position.z) {
                fn_800FE8D8(entity, 1, 1, 4, 0);
                return 1;
            }
        }
    }

    height = entity->heightA50;
    if (height > entity->transform.position.y && height < entity->limit2E0 && height != entity->referenceY &&
        entity->referenceY + 150.0f < height && height < entity->referenceY + 250.0f &&
        entity->referenceY - 60.0f <= player->referenceY && player->referenceY <= entity->referenceY + 60.0f &&
        (entity->valueAD4 != 0.0f || entity->valueADC != 0)) {
        fn_800FE8D8(entity, 1, 20, 0, 0);
        return 1;
    }
    return 0;
}
