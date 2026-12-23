#include "game.h"
#include "game_entity.h"

typedef struct Actor1270 {
    u8 pad0[0x250];
    void *owner;
    u8 pad254[0x7A8 - 0x254];
    u32 flags7A8;
    u8 pad7AC[0x1270 - 0x7AC];
} Actor1270;

typedef struct ActorA88 {
    u8 pad0[0x94];
    u8 kind;
    u8 pad95[0x250 - 0x95];
    void *owner;
    u8 pad254[0xA88 - 0x254];
} ActorA88;

/* Words of Game that game.h does not name. */
typedef struct Actors {
    u8 pad0[0x4];
    Actor1270 *actors4;
    ActorA88 *actors8;
    u8 padC[0x38 - 0xC];
    u32 count38;
    u32 count3C;
} Actors;

#define A ((Actors *)lbl_803381B0)

void fn_8019C7CC(void *);

void fn_80111DCC(void)
{
    Actor1270 *a;
    ActorA88 *b;

    for (a = A->actors4; a < A->actors4 + A->count38; a++) {
        if (a->owner != 0 && a->owner == &lbl_802C6280) {
            a->flags7A8 |= 0x80000000;
        }
    }
    for (b = A->actors8; b < A->actors8 + A->count3C; b++) {
        if (b->owner != 0 && b->kind != 8 && b->kind != 0x49 && b->kind != 0x4A && b->kind != 0xEA
            && b->kind != 0xEB && b->owner == &lbl_802C6280) {
            fn_8019C7CC(b);
        }
    }
}
