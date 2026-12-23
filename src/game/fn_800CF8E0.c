#include "game.h"

/* The object the effect watches; only the fields read here are listed. */
typedef struct EffectOwner {
    u8 pad0[0x8C];
    u32 flags8C;
    s32 id90; /* only the high half is compared with ownerId */
} EffectOwner;

/* Per-effect work at Effect+0x114. */
typedef struct EffectWork {
    u8 pad0[0xC];
    EffectOwner *owner; /* 0x0C */
    s32 ownerId;        /* 0x10 */
    GameVec3 target;    /* 0x14 */
    GameVec3 step;      /* 0x20 */
    f32 time;           /* 0x2C */
    f32 delay;          /* 0x30 */
} EffectWork;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position; /* 0x40 */
    u8 pad4C[0x98 - 0x4C];
    f32 value98;
    u8 pad9C[0xA4 - 0x9C];
    u8 stateA4;
    u8 kindA5;
    u8 stepA6;
    u8 padA7[0xB4 - 0xA7];
    f32 valueB4;
    u8 padB8[0xC4 - 0xB8];
    f32 valueC4;
    u8 padC8[0xD0 - 0xC8];
    u32 flagsD0;
    u8 padD4[0x10C - 0xD4];
    u32 mode10C;
    u8 pad110[0x114 - 0x110];
    EffectWork work; /* 0x114 */
    u8 pad148[0x22C - 0x148];
    u32 flags22C;
} Effect;

void fn_800C5758(Effect *);
void fn_8019CAC0(Effect *);

void fn_800CF8E0(Effect *e)
{
    EffectWork *work = &e->work;

    if (e->stateA4 == 0) {
        if (e->kindA5 == 0) {
            e->flags22C |= 0x40000;
            e->flagsD0 |= 8;
        }
    }
    fn_800C5758(e);
    switch (e->kindA5) {
    case 0:
        switch (e->stepA6) {
        case 0:
            work->step.x = e->position.x - work->target.x;
            work->step.y = e->position.y - work->target.y;
            work->step.z = work->target.z - e->value98;
            work->step.x /= work->time;
            work->step.y /= work->time;
            work->step.z /= work->time;
            e->stepA6++;
            break;
        case 1:
            e->position.x -= work->step.x;
            e->position.y -= work->step.y;
            e->value98 += work->step.z;
            work->time -= 1.0f;
            if (work->time < 0.0f) {
                e->stepA6++;
            }
            break;
        case 2:
            e->mode10C = 0x01040100;
            e->stepA6++;
        case 3:
            e->flags22C |= 0x40000;
            e->value98 += 0.02f;
            e->valueB4 *= 0.94f;
            break;
        }
    case 1:
        if (*(u32 *)((u8 *)lbl_803381B0 + 0xA88) & 0x80000) {
            fn_8019CAC0(e);
        }
        break;
    case 2:
        switch (e->stepA6) {
        case 0:
            work->step.x = work->target.x - e->value98;
            work->step.y = e->position.y - work->target.y;
            work->step.z = e->position.z - work->target.z;
            work->step.x /= work->time;
            work->step.y /= work->time;
            work->step.z /= work->time;
            e->stepA6++;
            break;
        case 1:
            e->position.z -= work->step.z;
            e->position.y -= work->step.y;
            e->value98 += work->step.x;
            work->time -= 1.0f;
            if (work->time < 0.0f) {
                e->stepA6++;
            }
            break;
        case 2:
            e->mode10C = 0x01040100;
            e->stepA6++;
        case 3:
            e->flags22C |= 0x40000;
            e->value98 += 0.02f;
            e->valueB4 *= 0.94f;
            break;
        }
        break;
    case 3:
        switch (e->stepA6) {
        case 0:
            e->mode10C = 0x01040100;
            e->valueB4 = 1.0f;
            work->delay -= 1.0f;
            if (work->delay < 0.0f) {
                e->mode10C = 0;
                e->valueB4 = 255.0f;
                e->stepA6++;
            }
            break;
        case 1:
            work->step.x = 30.0f;
            work->step.y = e->position.y - work->target.y;
            work->step.z = e->position.z - work->target.z;
            work->step.x /= work->time;
            work->step.y /= work->time;
            work->step.z /= work->time;
            work->target.x = (work->target.x - e->value98) / work->time;
            e->stepA6++;
            break;
        case 2:
            e->position.x -= work->step.x;
            e->position.z -= work->step.z;
            e->position.y -= work->step.y;
            e->value98 += work->target.x;
            work->time -= 1.0f;
            if (work->time < 0.0f) {
                work->time = 10.0f;
                e->stepA6++;
            }
            break;
        case 3:
            work->time -= 1.0f;
            if (work->time < 0.0f) {
                e->mode10C = 0x01040100;
                e->stepA6++;
            }
            break;
        case 4:
            e->mode10C = 0x01040100;
            e->value98 += 0.02f;
            e->valueC4 = 0.9f;
            break;
        }
        if (work->owner != NULL && (work->owner->flags8C & 7) == 7
            && (work->owner->id90 & 0xFFFF0000) != (work->ownerId & 0xFFFF0000)) {
            if (e->stepA6 > 1) {
                e->stepA6 = 4;
            } else {
                fn_8019CAC0(e);
            }
        }
        break;
    }
}
