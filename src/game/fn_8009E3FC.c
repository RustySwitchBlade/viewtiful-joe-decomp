#include "game_entity.h"

void fn_800A2080(GameEntity *entity, GameVec3 *vec);
void fn_80129D10(s32, s32);

/* Sets bit 31 of flags7A8; for state94 0xB1 it also calls fn_800A2080 with a zero vector and clears
   bits 0x9000 of flags8C. */
void fn_8009E3FC(GameEntity *entity) {
    if (entity->state94 == 0xB1) {
        GameVec3 pos;

        pos.x = 0.0f;
        pos.y = 0.0f;
        pos.z = 0.0f;
        fn_800A2080(entity, &pos);
        entity->flags8C &= ~0x9000;
    }
    fn_80129D10(0, 0x5F);
    entity->flags7A8 |= 0x80000000;
}
