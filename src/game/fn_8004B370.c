#include "game_entity.h"

static const f32 pool_801F9F74[3] = {0.95f, 0.0f, 0.0f};

void fn_801208B0(void* handle);

void fn_8004B370(GameEntity* entity) {
    int i;

    entity->flags7A8 &= ~0x200;
    entity->valueFB0 = 0;
    fn_801208B0(entity->handle7FC);
    entity->handle7FC = NULL;
    for (i = 0; i < 32; i++) {
        if (entity->links834[i] != NULL) {
            entity->links834[i]->valueC4 = pool_801F9F74[0];
            entity->links834[i] = NULL;
        }
    }
}
