#include "game.h"

/* Game's first entity array, with the size its entries have. */
typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x94 - 0x90];
    u8 state94;
    u8 pad95[0x98 - 0x95];
    u16 index98;
    u8 pad9A[0xFA8 - 0x9A];
} ActorFA8;

/* The words of Game this function uses. */
typedef struct {
    ActorFA8 *actors0;
    u8 pad4[0x36 - 0x4];
    s16 actorCount36;
} GameWords;
#define GAME ((GameWords *)lbl_803381B0)

void OSReport(const char *format, ...);
void fn_8019D424(ActorFA8 *);

/* Takes entry `slot` of Game's first entity array, or for -1 the first free one from index 1, and resets it;
   NULL if there is none. */
ActorFA8 *fn_8019C378(s32 kind, s32 slot) {
    s16 count = GAME->actorCount36;
    ActorFA8 *actor;
    s16 i;

    if (slot == -1) {
        for (i = 1; i < count; i++) {
            actor = &GAME->actors0[i];
            if (!(actor->flags8C & 1)) {
                break;
            }
        }
    } else {
        i = slot;
        actor = &GAME->actors0[i];
    }
    if (i >= count) {
        OSReport("NO PULL MU\n");
        return NULL;
    }
    fn_8019D424(actor);
    actor->state94 = kind;
    actor->index98 = i;
    return actor;
}
