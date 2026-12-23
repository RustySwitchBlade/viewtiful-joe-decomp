#include "game.h"
#include "game_entity.h"

typedef struct EntityLists {
    u8 *objects;
    u8 *actors;
    u8 *enemies;
    u8 padC[0x34 - 0xC];
    u32 objectCount;
    u32 actorCount;
    u32 enemyCount;
} EntityLists;

#define LISTS ((EntityLists *)lbl_803381B0)

/* fn_800EA708 with a flag for each of its four groups that leaves the group out: collects the entities whose
   flags8C has all of `flags` and none of `limit`, 256 at most, and returns how many there are. */
int fn_800EA898(GameEntity **entities, u32 flags, int limit)
{
    s16 count = 0;
    s16 i;
    GameEntity *entity;

    if (!(lbl_803381B0->flagsA80 & 0x400000)) {
        for (i = 0; i < LISTS->enemyCount; i++) {
            entity = (GameEntity *)(LISTS->enemies + i * 0xA88);
            if ((entity->flags8C & flags) == flags && !(entity->flags8C & limit)) {
                entities[count] = entity;
                count++;
                if (count > 255) {
                    return count;
                }
            }
        }
    }
    if (!(lbl_803381B0->flagsA80 & 0x800000)) {
        for (i = 0; i < LISTS->actorCount; i++) {
            entity = (GameEntity *)(LISTS->actors + i * 0x1270);
            if ((entity->flags8C & flags) == flags && !(entity->flags8C & limit)) {
                entities[count] = entity;
                count++;
                if (count > 255) {
                    return count;
                }
            }
        }
    }
    if (!(lbl_803381B0->flagsA80 & 0x1000000)) {
        for (i = 0; i < LISTS->objectCount; i++) {
            entity = (GameEntity *)(LISTS->objects + i * 0xFA8);
            if ((entity->flags8C & flags) == flags && !(entity->flags8C & limit)) {
                entities[count] = entity;
                count++;
                if (count > 255) {
                    return count;
                }
            }
        }
    }
    if (!(lbl_803381B0->flagsA80 & 0x2000000)) {
        entity = &lbl_802C6280;
        if ((entity->flags8C & flags) == flags && !(entity->flags8C & limit)) {
            entities[count] = entity;
            count++;
            if (count > 255) {
                return count;
            }
        }
    }
    return count;
}
