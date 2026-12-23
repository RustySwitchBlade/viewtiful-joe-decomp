#include "game.h"
#include "game_entity.h"

void fn_8003C870(GameVec3 position, GameVec3 vector, GameVec3 extra, int flag);
u32 fn_8019D630(void);

/* Spins the entity and emits particles from vector19C every 5 frames */
void fn_8003C968(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484 * entity->value9EC;
    GameVec3 vector = { 15.0f, 6.0f, 1.0f };
    GameVec3 extra;

    memset(&extra, 0, sizeof(extra));
    switch (entity->state92) {
    case 0:
        entity->state92++;
        entity->valueA8 = 0.0f;
        break;
    case 1:
        entity->valueA8 += step;
        entity->valueA4 += step * 3.1415927f / 180.0f;
        if (entity->valueA8 > 5.0f) {
            entity->valueA8 = 0.0f;
            fn_8003C870(entity->vector19C, vector, extra, fn_8019D630() & 1);
        }
        break;
    }
}
