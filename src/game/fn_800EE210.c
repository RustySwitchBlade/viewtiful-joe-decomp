#include "game.h"
#include "game_entity.h"

/* The entity's six linked entities at 0x808, which GameEntity does not have yet. */
typedef struct {
    u8 pad0[0x808];
    GameEntity *links808[6];
} LinkedEntity;

/* Copies bit 0x4 of flags8C from the entity to each entity it links to. */
void fn_800EE210(GameEntity *entity)
{
    s16 i;

    for (i = 0; i <= 5; i++) {
        GameEntity *link = ((LinkedEntity *)entity)->links808[i];

        if (link != NULL) {
            if (entity->flags8C & 4) {
                link->flags8C |= 4;
            } else {
                link->flags8C &= ~4;
            }
        }
    }
}
