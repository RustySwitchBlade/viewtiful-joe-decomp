#include "game.h"

typedef struct ActorLink {
    u32 flags0;
} ActorLink;

/* The entity fields this function touches, by offset. */
typedef struct Actor {
    u8 pad0[0x60];
    GameVec3 position60;
    u8 pad6C[0x91 - 0x6C];
    u8 state91;
    u8 pad92[0x95 - 0x92];
    u8 state95;
    u8 pad96[0x9C - 0x96];
    s16 speed9C;
    u8 pad9E[0x304 - 0x9E];
    ActorLink *link304;
    u8 pad308[0x7AC - 0x308];
    GameVec3 start7AC;
    u8 pad7B8[0x7C4 - 0x7B8];
    s16 value7C4;
    s16 value7C6;
    s16 value7C8;
    s16 value7CA;
    s16 value7CC;
    u8 pad7CE[0x808 - 0x7CE];
    struct Actor *part808;
    struct Actor *part80C;
    struct Actor *part810;
    struct Actor *part814;
    struct Actor *part818;
} Actor;

s32 fn_80129D10(s32, s32);

/* Moves the entity along z and its first three linked objects along z, x and x by speed9C, each to at most 600 from
   start7AC: +z, -z, +x, -x in mode 1 (state91) and the opposite directions in mode 2. When the entity reaches its
   limit, value7C4 takes the mode and a flag behind link304 of the last two linked objects is set (mode 1) or cleared
   (mode 2). */
void fn_800F50FC(Actor *entity) {
    Actor *part808 = entity->part808;
    Actor *part80C = entity->part80C;
    Actor *part810 = entity->part810;
    Actor *part814 = entity->part814;
    Actor *part818 = entity->part818;

    if (entity->state95 != 0) {
        switch (entity->state91) {
        case 0:
            break;
        case 1:
            if (entity->value7CA == 0) {
                fn_80129D10(1, 4);
                entity->value7CA = 1;
            }
            entity->position60.z += entity->speed9C;
            if (entity->position60.z >= entity->start7AC.z + 600.0f) {
                if (entity->value7CC == 0) {
                    fn_80129D10(1, 7);
                    entity->value7CC = 1;
                }
                entity->position60.z = entity->start7AC.z + 600.0f;
                entity->value7C4 = 1;
                if (part818 != NULL) {
                    part818->link304->flags0 |= 0x4000000;
                }
                if (part814 != NULL) {
                    part814->link304->flags0 |= 0x4000000;
                }
            }
            if (part808 != NULL) {
                part808->position60.z -= entity->speed9C;
                if (part808->position60.z <= part808->start7AC.z - 600.0f) {
                    part808->position60.z = part808->start7AC.z - 600.0f;
                }
            }
            if (part80C != NULL) {
                part80C->position60.x += entity->speed9C;
                if (part80C->position60.x >= part80C->start7AC.x + 600.0f) {
                    part80C->position60.x = part80C->start7AC.x + 600.0f;
                }
            }
            if (part810 != NULL) {
                part810->position60.x -= entity->speed9C;
                if (part810->position60.x <= part810->start7AC.x - 600.0f) {
                    part810->position60.x = part810->start7AC.x - 600.0f;
                }
            }
            break;
        case 2:
            if (entity->value7C6 == 0) {
                fn_80129D10(1, 4);
                entity->value7C6 = 1;
            }
            entity->position60.z -= entity->speed9C;
            if (entity->position60.z <= entity->start7AC.z - 600.0f) {
                if (entity->value7C8 == 0) {
                    fn_80129D10(1, 7);
                    entity->value7C8 = 1;
                }
                entity->position60.z = entity->start7AC.z - 600.0f;
                entity->value7C4 = 2;
                if (part818 != NULL) {
                    part818->link304->flags0 &= ~0x4000000;
                }
                if (part814 != NULL) {
                    part814->link304->flags0 &= ~0x4000000;
                }
            }
            if (part808 != NULL) {
                part808->position60.z += entity->speed9C;
                if (part808->position60.z >= part808->start7AC.z + 600.0f) {
                    part808->position60.z = part808->start7AC.z + 600.0f;
                }
            }
            if (part80C != NULL) {
                part80C->position60.x -= entity->speed9C;
                if (part80C->position60.x <= part80C->start7AC.x - 600.0f) {
                    part80C->position60.x = part80C->start7AC.x - 600.0f;
                }
            }
            if (part810 != NULL) {
                part810->position60.x += entity->speed9C;
                if (part810->position60.x >= part810->start7AC.x + 600.0f) {
                    part810->position60.x = part810->start7AC.x + 600.0f;
                }
            }
            break;
        }
    }
}
