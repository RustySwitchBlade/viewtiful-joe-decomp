#include "game.h"

typedef struct ActorLink {
    u32 flags0;
} ActorLink;

/* The entity fields this function touches, by offset. */
typedef struct Actor {
    u8 pad0[0x60];
    GameVec3 position60;
    u8 pad6C[0x8C - 0x6C];
    u32 flags8C;
    u8 state90;
    u8 pad91[0x95 - 0x91];
    u8 state95;
    u8 pad96[0x9C - 0x96];
    s16 speed9C;
    u8 pad9E[0x2D0 - 0x9E];
    s32 value2D0;
    u8 pad2D4[0x304 - 0x2D4];
    ActorLink *link304;
    u8 pad308[0x808 - 0x308];
    struct Actor *part808;
    struct Actor *part80C;
    struct Actor *part810;
    struct Actor *part814;
    struct Actor *part818;
} Actor;

Actor *fn_800F47C8(int a, int b, int c, int d, f32 x, int e, f32 y, f32 z, f32 w, int f, u8 group);

/* Sets flag 0x40000000 in flags8C and advances state90 by one. With state95 set it also creates part814 and
   part818, 50 above and below the entity, and with state95 1 or 2 also part808, part80C and part810, which
   fn_800F50FC moves.
   With state95 1 those three and the entity are the corners of a square around a point 600 along z from it, and a flag
   behind link304 of part814 and part818 is cleared; with state95 2 they are placed at the entity. */
void fn_800F4E3C(Actor *entity) {
    Actor *part814;
    Actor *part818;

    entity->flags8C |= 0x40000000;
    if (entity->state95 == 0) {
        entity->state90++;
        return;
    }
    part814 = fn_800F47C8(-1, 0x40003, 0xF1, 0, 0.0f, entity->value2D0, entity->position60.x,
                          entity->position60.y + 50.0f, entity->position60.z, 0x202, 0);
    entity->part814 = part814;
    part818 = fn_800F47C8(-1, 0x40003, 0xF2, 0, 0.0f, entity->value2D0, entity->position60.x,
                          entity->position60.y - 50.0f, entity->position60.z, 0x202, 0);
    entity->part818 = part818;
    if (entity->state95 == 1) {
        if (part818 != NULL) {
            part818->link304->flags0 &= ~0x4000000;
        }
        if (part814 != NULL) {
            part814->link304->flags0 &= ~0x4000000;
        }
        entity->part808 = fn_800F47C8(-1, 0x40007, 0xB3, 0, 3.1415927f, entity->value2D0, entity->position60.x,
                                      entity->position60.y, entity->position60.z + 1200.0f, 0x202, 0);
        entity->part80C = fn_800F47C8(-1, 0x40007, 0xB3, 0, 1.5707964f, entity->value2D0,
                                      entity->position60.x - 600.0f, entity->position60.y,
                                      entity->position60.z + 600.0f, 0x202, 0);
        entity->part810 = fn_800F47C8(-1, 0x40007, 0xB3, 0, -1.5707964f, entity->value2D0,
                                      entity->position60.x + 600.0f, entity->position60.y,
                                      entity->position60.z + 600.0f, 0x202, 0);
    }
    if (entity->state95 == 2) {
        entity->part808 = fn_800F47C8(-1, 0x40007, 0xB3, 0, 3.1415927f, entity->value2D0, entity->position60.x,
                                      entity->position60.y, entity->position60.z, 0x202, 0);
        entity->part80C = fn_800F47C8(-1, 0x40007, 0xB3, 0, 1.5707964f, entity->value2D0, entity->position60.x,
                                      entity->position60.y, entity->position60.z, 0x202, 0);
        entity->part810 = fn_800F47C8(-1, 0x40007, 0xB3, 0, -1.5707964f, entity->value2D0, entity->position60.x,
                                      entity->position60.y, entity->position60.z, 0x202, 0);
    }
    entity->speed9C = 5;
    entity->state90++;
}
