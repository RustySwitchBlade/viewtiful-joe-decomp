#include "game_entity.h"

void fn_8005D564(GameEntity* entity, int modeA, int modeB);

/* Sets the two 2-bit modes in flags17C (bits 0x03000000 from modeB, 0x00C00000 from modeA):
   2 clears both bits, 0 selects the upper bit, anything else the lower one. */
void fn_80018CF0(GameEntity* entity, int modeA, int modeB) {
    if (entity->state94 == 8 || entity->state94 == 0x81) {
        return;
    }
    if (entity->state94 == 0x14) {
        fn_8005D564(entity, modeA, modeB);
        return;
    }
    if (modeB == 2) {
        entity->flags17C &= ~0x03000000;
    } else if (modeB == 0) {
        entity->flags17C = (entity->flags17C | 0x02000000) & ~0x01000000;
    } else {
        entity->flags17C = (entity->flags17C & ~0x02000000) | 0x01000000;
    }
    if (modeA == 2) {
        entity->flags17C &= ~0x00C00000;
    } else if (modeA == 0) {
        entity->flags17C = (entity->flags17C | 0x00800000) & ~0x00400000;
    } else {
        entity->flags17C = (entity->flags17C & ~0x00800000) | 0x00400000;
    }
}
