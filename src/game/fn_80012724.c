#include "game_entity.h"

void fn_801208B0(void* handle);

void fn_80012724(GameEntity* entity) {
    int i;

    entity->flags7A8 &= ~0x200;
    entity->valueFB0 = 0;
    fn_801208B0(entity->handle7FC);
    entity->handle7FC = NULL;
    for (i = 0; i < 32; i++) {
        if (entity->links834[i] != NULL) {
            entity->links834[i]->valueC4 = 0.95f;
            entity->links834[i] = NULL;
        }
    }
}
