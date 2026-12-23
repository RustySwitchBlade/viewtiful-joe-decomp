#include "game.h"

struct Actor;

typedef struct Linked {
    u8 pad0[0x9D4];
    f32 value9D4;
    f32 value9D8;
    f32 value9DC;
    u8 pad9E0[0x1060 - 0x9E0];
    struct Actor *owner1060;
} Linked;

typedef struct Actor {
    u8 pad0[0x78];
    f32 value78;
    f32 value7C;
    f32 value80;
    u8 pad84[0x8C - 0x84];
    u32 flags8C;
    u8 state90;
    u8 pad91[0x94 - 0x91];
    u8 kind94;
    u8 value95;
    u8 pad96[0xA2 - 0x96];
    s16 valueA2;
    u8 padA4[0x17C - 0xA4];
    u32 flags17C;
    u8 pad180[0x184 - 0x180];
    GameVec3 position184;
    u8 pad190[0x9B6 - 0x190];
    s16 linked;
    u8 pad9B8[0x9BA - 0x9B8];
    s16 parts;
    u8 pad9BC[0x9E4 - 0x9BC];
    f32 value9E4;
    u8 pad9E8[0xFAC - 0x9E8];
    s16 valueFAC;
    u8 padFAE[0x1060 - 0xFAE];
    Linked *children[11]; /* `parts` entries (at most 8), then `linked` entries (at most 3) */
} Actor;

Linked *fn_8009F3C4(s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32);
f32 fn_8019D6A4(void);
void fn_800BDDC8(Actor *, GameVec3 *, s32);

/* Sets up an actor by its kind94: scale, the parts made by fn_800BDDC8, and the linked actors stored after them. */
void fn_800BD998(Actor *actor)
{
    GameVec3 offsetsCF[5] = {
        { 0.0f, 100.0f, -810.0f },
        { 0.0f, 150.0f, -160.0f },
        { 0.0f, 130.0f, 510.0f },
        { 0.0f, -150.0f, 1050.0f },
        { 0.0f, 330.0f, 1230.0f },
    };
    GameVec3 offsetsD0[8] = {
        { 0.0f, 400.0f, -1800.0f },
        { 0.0f, 300.0f, -470.0f },
        { 0.0f, 600.0f, 500.0f },
        { 0.0f, 170.0f, 1500.0f },
        { 0.0f, 800.0f, 2360.0f },
        { 0.0f, 40.0f, 2940.0f },
        { 0.0f, 780.0f, 3720.0f },
        { 0.0f, -220.0f, 4280.0f },
    };
    GameVec3 offsetsOther[8] = {
        { 0.0f, 400.0f, -1600.0f },
        { 0.0f, 300.0f, -600.0f },
        { 0.0f, 600.0f, 1350.0f },
        { 0.0f, -170.0f, 1350.0f },
        { 0.0f, 500.0f, 300.0f },
        { 0.0f, -240.0f, 500.0f },
        { 0.0f, -500.0f, -500.0f },
        { 0.0f, -520.0f, -1200.0f },
    };
    GameVec3 linkedOffsets[3] = {
        { 0.0f, 340.0f, -0.0f },
        { 0.0f, 340.0f, -300.0f },
        { 0.0f, 340.0f, 300.0f },
    };
    Linked *linked;
    s16 i;
    s32 count;

    actor->valueA2 = -1;
    actor->valueFAC = 3000;
    actor->flags8C &= ~0x700;
    actor->flags8C |= 0x10100040;
    actor->value78 = actor->value7C = actor->value80 = 2.0f;
    if (actor->kind94 == 0xCF) {
        count = 5;
        fn_800BDDC8(actor, offsetsCF, count);
        actor->parts = count;
        linked = fn_8009F3C4(-1, 0x4006B747, 0xF9, actor->value95 + 1, 0xFF, 0x202, 0xFF, 0, 0.0f,
                             actor->position184.x, actor->position184.y, actor->position184.z);
        if (linked != NULL) {
            linked->value9D4 = 0.0f;
            linked->value9D8 = 120.0f;
            linked->value9DC = -100.0f;
            linked->owner1060 = actor;
            actor->children[actor->parts] = linked;
            actor->linked = 1;
        }
    } else if (actor->kind94 == 0xD0) {
        count = 8;
        fn_800BDDC8(actor, offsetsD0, count);
        actor->parts = count;
        count = 2;
        for (i = 0; i < count; i++) {
            linked = fn_8009F3C4(-1, 0x4006B747, 0xF9, i + 1, 0xFF, 0x202, 0xFF, 0, 0.0f,
                                 actor->position184.x, actor->position184.y, actor->position184.z);
            if (linked != NULL) {
                linked->owner1060 = actor;
                linked->value9D4 = linkedOffsets[i].x;
                linked->value9D8 = linkedOffsets[i].y;
                linked->value9DC = linkedOffsets[i].z;
                actor->children[actor->parts + i] = linked;
            }
        }
        actor->linked = count;
    } else {
        actor->value78 = actor->value7C = actor->value80 = 4.0f;
        count = 8;
        fn_800BDDC8(actor, offsetsOther, count);
        actor->parts = count;
        count = 3;
        for (i = 0; i < count; i++) {
            linked = fn_8009F3C4(-1, 0x4006B747, 0xF9, i + 1, 0xFF, 0x202, 0xFF, 0, 0.0f,
                                 actor->position184.x, actor->position184.y, actor->position184.z);
            if (linked != NULL) {
                linked->owner1060 = actor;
                linked->value9D4 = linkedOffsets[i].x;
                linked->value9D8 = linkedOffsets[i].y;
                linked->value9DC = linkedOffsets[i].z;
                actor->children[actor->parts + i] = linked;
                actor->linked = count;
            }
        }
    }
    actor->value9E4 = fn_8019D6A4() * 15.0f;
    actor->flags17C &= ~0x70000000;
    actor->state90 = 1;
}
