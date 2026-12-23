#include "game.h"
int fn_800EA898(GameEntity **entities, u32 flags, int limit);
void fn_800D84C0(void *);

void fn_800D8590(void) {
    GameEntity *entities[256];
    s16 i = 0;
    int count = fn_800EA898(entities, 1, 0);
    while (i < count) {
        GameEntity *entity = entities[i];
        if (entity->state97 == 1)
            fn_800D84C0(entity);
        if (entity->state97 == 3)
            fn_800D84C0(entity);
        i = (s16)(i + 1);
    }
}
