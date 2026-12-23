#include "game.h"

/* The entity fields this function uses, in the entry sizes of Game's arrays at 0x8 and 0x4. */
typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x94 - 0x90];
    u8 state94;
    u8 pad95[0x2C4 - 0x95];
    u32 flags2C4;
    u8 pad2C8[0xA88 - 0x2C8];
} ActorA88;

typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x94 - 0x90];
    u8 state94;
    u8 pad95[0x2C4 - 0x95];
    u32 flags2C4;
    u8 pad2C8[0x1270 - 0x2C8];
} Actor1270;

/* The words of Game this function uses; game.h names some of them. */
typedef struct {
    u8 pad0[4];
    Actor1270 *actors4;
    ActorA88 *actors8;
    u8 padC[0x10 - 0xC];
    GameWorldObject *worldObjects;
    u8 pad14[0x38 - 0x14];
    u32 actor4Count;
    u32 actor8Count;
    u8 pad40[0x44 - 0x40];
    u32 worldObjectCount;
    u8 pad48[0xA98 - 0x48];
    u32 flagsA98;
    u8 padA9C[0xAA4 - 0xA9C];
    u32 flagsAA4;
    u8 padAA8[0x4C2E0 - 0xAA8];
    u32 active4C2E0[1]; /* one bit per world object */
} GameWords;
#define GAME ((GameWords *)lbl_803381B0)

void fn_800FC5E0(s32);

/* Sets bit 0x40000 of the active world objects (except type 0x11D) and of the active entities of some types in two
   of Game's arrays, then copies bit 0x01000000 of flagsAA4 to bit 0x100 of flagsA98. */
void fn_8019A980(s32 unused) {
    u32 *active = GAME->active4C2E0;
    s32 i;

    fn_800FC5E0(0);
    for (i = 0; i < GAME->worldObjectCount; i++) {
        if ((active[i >> 5] >> (i & 31)) & 1) {
            GameWorldObject *object = &GAME->worldObjects[i];
            if (object->type222 != 0x11D) {
                object->value22C |= 0x40000;
            }
        }
    }
    for (i = 0; i < GAME->actor8Count; i++) {
        ActorA88 *actor = &GAME->actors8[i];
        if (actor->flags8C & 1) {
            if (actor->state94 == 1 || actor->state94 == 9 || actor->state94 == 10 || actor->state94 == 11 ||
                actor->state94 == 0x65) {
                actor->flags2C4 |= 0x40000;
            }
        }
    }
    for (i = 0; i < GAME->actor4Count; i++) {
        Actor1270 *actor = &GAME->actors4[i];
        if (actor->flags8C & 1) {
            if (actor->state94 == 0xE0 || actor->state94 == 0x52) {
                actor->flags2C4 |= 0x40000;
            }
        }
    }
    if (GAME->flagsAA4 & 0x01000000) {
        GAME->flagsA98 |= 0x100;
    } else {
        GAME->flagsA98 &= ~0x100;
    }
}
