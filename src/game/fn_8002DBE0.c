#include "game_entity.h"

/* Selects one of three bits in each of two 3-bit groups of flags17C; type 4 entities use
   a different pair of groups. A value outside 0-2 leaves its group cleared. */
void fn_8002DBE0(GameEntity* entity, int low, int high) {
    u32 flags;

    if (entity->state94 == 4) {
        flags = entity->flags17C & ~0x3F0;
        entity->flags17C = flags;
        if (high == 0) {
            entity->flags17C = flags | 0x200;
        } else if (high == 1) {
            entity->flags17C = flags | 0x100;
        } else if (high == 2) {
            entity->flags17C = flags | 0x80;
        }
        if (low == 0) {
            entity->flags17C |= 0x40;
        } else if (low == 1) {
            entity->flags17C |= 0x20;
        } else if (low == 2) {
            entity->flags17C |= 0x10;
        }
    } else {
        flags = entity->flags17C & ~0x007E0000;
        entity->flags17C = flags;
        if (high == 0) {
            entity->flags17C = flags | 0x00400000;
        } else if (high == 1) {
            entity->flags17C = flags | 0x00200000;
        } else if (high == 2) {
            entity->flags17C = flags | 0x00100000;
        }
        if (low == 0) {
            entity->flags17C |= 0x00080000;
        } else if (low == 1) {
            entity->flags17C |= 0x00040000;
        } else if (low == 2) {
            entity->flags17C |= 0x00020000;
        }
    }
}
