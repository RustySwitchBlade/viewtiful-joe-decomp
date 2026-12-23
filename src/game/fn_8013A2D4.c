/* Helpers of a stage script: fn_80138644 calls fn_8013A5B8, fn_801399C8 calls the other three. Their
   constants are the pool 0x802070C8..0x80207158. */
#include "game.h"

/* The entity fields this file touches, by offset. */
typedef struct Actor {
    u8 pad0[0x90];
    u8 kind90;
    u8 pad91[0x94 - 0x91];
    u8 state94;
    u8 pad95[0x104 - 0x95];
    f32 value104;
    u8 pad108[0x184 - 0x108];
    GameVec3 position184;
    GameVec3 rotation190;
    u8 pad19C[0x250 - 0x19C];
    u8 link250[0x784 - 0x250];
    struct Actor *next784;
    u8 pad788[0x794 - 0x788];
    u8 value794;
    u8 pad795[0x7A8 - 0x795];
    u32 flags7A8;
} Actor;

/* The stage-script controller; fn_80138644 adds 1 to counter1A4 after its call of fn_8013A5B8 if the
   byte at 0xCC is above 3. */
typedef struct {
    u8 pad0[0xA8];
    f32 valueA8;
    u8 padAC[0xB0 - 0xAC];
    f32 timerB0;
    u8 padB4[0x1A4 - 0xB4];
    s16 counter1A4;
} Ctl;

/* The object fn_800C513C returns. */
typedef struct {
    u8 pad0[0x60];
    f32 value60;
    u8 pad64[0x98 - 0x64];
    f32 value98;
} Object;

/* The 0x2C-byte record fn_8009F350 and fn_800F4758 spawn from. */
typedef struct {
    s32 value0;
    s32 type4;
    s16 value8;
    s16 valueA;
    s32 valueC;
    f32 rotationY;
    s32 value14;
    GameVec3 position;
    s32 value24;
    u8 value28;
    u8 pad29[3];
} SpawnDef;

#define PI 3.1415927f

void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
Actor *fn_8009F350(SpawnDef *);
Actor *fn_8009F844(s32);
Object *fn_800C513C(s32, s32, GameVec3 *);
int fn_800E348C(Actor *, int, int, int, int);
void fn_800EA618(void *, Actor *, int);
Actor *fn_800F4758(SpawnDef *);
void fn_800F93A4(Actor *, s32, s32, s32, s32);
void fn_8013B9D0(Actor *);
u32 fn_8019D630(void);
f32 fn_8019D6A4(void);
f32 fn_8019D704(void);

/* Up to twice per call, while valueA8 is below 25: spawns an entity from the first record and a linked one
   from the second, puts the linked one at the position184 of the entity fn_8009F844(0x49) returns, moved by
   -35..44 in y, adds 1 to valueA8 and sets timerB0 to 3..17. If the second spawn fails, the first entity gets
   the top bit of flags7A8. */
void fn_8013A2D4(Ctl *self)
{
    SpawnDef def = {-1, 0x2B707, 0, 0x10, 0, PI, 0xFF, {0.0f, 0.0f, 0.0f}, 2, 0xFF};
    SpawnDef linkedDef = {-1, 0x40007, 0, 0x2F, 0, PI, 0xFF, {0.0f, 0.0f, 0.0f}, 2, 0};
    Actor *source = fn_8009F844(0x49);
    Actor *entity;
    Actor *linked;
    s16 value;
    s16 i;

    if (source != NULL) {
        for (i = 0; i < 2; i++) {
            if (self->valueA8 < 25.0f) {
                entity = fn_8009F350(&def);
                if (entity != NULL) {
                    linked = fn_800F4758(&linkedDef);
                    if (linked != NULL) {
                        linked->position184 = source->position184;
                        value = (u8)(fn_8019D630() % 80) - 35;
                        linked->position184.y += value;
                        fn_800EA618(entity->link250, linked, 0);
                        value = (u8)(fn_8019D630() % 15) + 3;
                        self->timerB0 = value;
                        self->valueA8 += 1.0f;
                    } else {
                        entity->flags7A8 |= 0x80000000;
                    }
                }
            }
        }
    }
}

/* Sets kind90 to 6 on every listed entity whose state94 is 0x10, and calls fn_8013B9D0 on those whose
   flags7A8 has its top bit clear. fn_801399C8 passes the controller, which is not used. */
void fn_8013A550(Ctl *self)
{
    Actor *actor;

    for (actor = (Actor *)lbl_803381B0->entityListC78; actor != NULL; actor = actor->next784) {
        if (actor->state94 == 0x10) {
            actor->kind90 = 6;
            if (!(actor->flags7A8 & 0x80000000)) {
                fn_8013B9D0(actor);
            }
        }
    }
}

/* Timed events: at fixed values of counter1A4 it calls fn_800E348C on the entity fn_8009F844(2) returns and
   usually sets that entity's value104, and over two ranges of the counter it moves the entity down by 5 or up
   by 3.2 per call. */
void fn_8013A5B8(Ctl *self)
{
    Actor *player = (Actor *)&lbl_802C6280;
    Actor *actor = fn_8009F844(2);

    switch (self->counter1A4) {
    case 0x1BF:
    case 0x1C2:
    case 0x1C5:
    case 0x1C8:
        if (actor != NULL) {
            fn_800E348C(actor, 0x10, 0, 0, 3);
            actor->value104 = 0.45f;
        }
        break;
    case 0x1CB:
        if (actor != NULL) {
            fn_800E348C(actor, 7, 0, 1, 15);
            actor->value104 = 1.0f;
        }
        break;
    case 0x1DF:
        if (actor != NULL) {
            fn_800E348C(actor, 1, 0, 1, 15);
        }
        break;
    case 0x309:
    case 0x30C:
    case 0x30F:
    case 0x312:
        if (actor != NULL) {
            fn_800E348C(actor, 0x10, 0, 0, 3);
            actor->value104 = 0.45f;
        }
        break;
    case 0x316:
        if (actor != NULL) {
            fn_800E348C(actor, 7, 0, 1, 15);
            actor->value104 = 1.0f;
        }
        break;
    case 0x348:
    case 0x34B:
    case 0x34E:
        if (actor != NULL) {
            fn_800E348C(actor, 0x10, 0, 1, 3);
            actor->value104 = 0.45f;
        }
        break;
    case 0x352:
        if (actor != NULL) {
            fn_800E348C(actor, 1, 0, 1, 8);
            actor->value104 = 1.0f;
        }
        break;
    case 0x35A:
    case 0x35D:
    case 0x360:
    case 0x363:
        if (actor != NULL) {
            fn_800E348C(actor, 0x10, 0, 0, 3);
            actor->value104 = 0.45f;
        }
        break;
    case 0x366:
        if (actor != NULL) {
            fn_800F93A4(player, 0, 0, 1, 0);
            fn_800E348C(actor, 7, 0, 1, 15);
            actor->value104 = 1.0f;
        }
        break;
    case 0x3D2:
        if (actor != NULL) {
            fn_800E348C(actor, 1, 0, 1, 15);
        }
        break;
    case 0x930:
    case 0x933:
    case 0x936:
    case 0x939:
        if (actor != NULL) {
            fn_800E348C(actor, 0x10, 0, 0, 2);
            actor->value104 = 0.45f;
        }
        break;
    case 0x93C:
        if (actor != NULL) {
            fn_800E348C(actor, 7, 0, 1, 15);
            actor->value104 = 1.0f;
        }
        break;
    case 0x950:
        if (actor != NULL) {
            fn_800E348C(actor, 1, 0, 1, 15);
        }
        break;
    case 0x17C:
    case 0x2D0:
    case 0x901:
    case 0x9D8:
        if (actor != NULL) {
            fn_800E348C(actor, 7, 0, 1, 15);
        }
        break;
    case 0x9F3:
    case 0x9F6:
    case 0x9F9:
    case 0x9FC:
        if (actor != NULL) {
            fn_800E348C(actor, 0x10, 0, 0, 3);
            actor->value104 = 0.45f;
        }
        break;
    case 0x9FF:
        if (actor != NULL) {
            fn_800E348C(actor, 7, 0, 1, 15);
            actor->value104 = 1.0f;
        }
        break;
    case 0xA1E:
    case 0xA21:
    case 0xA24:
        if (actor != NULL) {
            fn_800E348C(actor, 0x10, 0, 0, 3);
            actor->value104 = 0.45f;
        }
        break;
    case 0xA27:
        if (actor != NULL) {
            fn_800E348C(actor, 1, 0, 1, 15);
            actor->value104 = 0.45f;
        }
        break;
    case 0xA8C:
        if (actor != NULL) {
            fn_800E348C(actor, 7, 0, 1, 2);
            actor->value104 = 1.0f;
        }
        break;
    case 0xAF0:
        if (actor != NULL) {
            fn_800E348C(actor, 1, 0, 1, 10);
            actor->value104 = 1.0f;
        }
        break;
    }
    if (actor != NULL) {
        if (self->counter1A4 >= 0xA29 && self->counter1A4 <= 0xA8B) {
            actor->position184.y -= 5.0f;
        }
        if (self->counter1A4 >= 0xA8D && self->counter1A4 <= 0xAEF) {
            actor->position184.y += 3.2f;
        }
    }
}

/* If the random number is odd: takes a point at a random offset from the entity fn_8009F844(0x49) returns
   and spawns an object 0x128 at what fn_800067D0 makes of it. */
void fn_8013AB2C(void)
{
    Actor *actor;
    Object *object;
    GameVec3 position;
    GameVec3 out;
    s32 i;

    if (fn_8019D630() & 1) {
        actor = fn_8009F844(0x49);
        if (actor != NULL) {
            for (i = 0; i < 1; i++) {
                position = actor->position184;
                position.z -= 20.0f;
                position.y += fn_8019D704() * 100.0f;
                position.x += fn_8019D704() * 40.0f;
                fn_800067D0((s8)actor->value794, 0x80000, &position, &actor->rotation190, NULL, &out, NULL, 0);
                object = fn_800C513C(0x128, 1, &out);
                if (object != NULL) {
                    object->value98 = 1.3f;
                    object->value60 -= fn_8019D6A4() * 5.0f;
                }
            }
        }
    }
}
