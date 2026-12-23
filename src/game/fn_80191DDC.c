#include "game.h"

typedef struct Actor91 {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0x9C - 0x92];
    s16 timer9C;
    u8 pad9E[0x198 - 0x9E];
    s32 value198;
} Actor91;

/* One timed call of fn_8018B2E8. */
typedef struct TimedEvent {
    s32 time0;
    s32 value4;
    s32 id8;
} TimedEvent;

/* Fields of Game that game.h does not name, or names with other types. */
typedef struct GameWords {
    u8 pad0[0xA70];
    u32 flagsA70;
    u8 padA74[0xA78 - 0xA74];
    u32 flagsA78;
    u8 padA7C[0xA80 - 0xA7C];
    u32 flagsA80;
    u8 padA84[0xC8C - 0xA84];
    u8 modeC8C;
    u8 modeC8D;
    u8 padC8E[0x1AF4 - 0xC8E];
    GameVec3 cameraTarget1AF4;
    u8 pad1B00[0x1B0C - 0x1B00];
    f32 value1B0C;
    f32 value1B10;
    u8 pad1B14[0x1B24 - 0x1B14];
    f32 value1B24;
    u8 pad1B28[0x524F0 - 0x1B28];
    s32 flags524F0;       /* 1: every event comes 10 later, 2: 10 earlier */
    s32 index524F4;
    s32 time524F8;
    s32 count524FC;
    TimedEvent *events52500;
} GameWords;

#define GAME ((GameWords *)lbl_803381B0)

f32 fn_800EAC80(f32, f32, f32, f32);
void fn_800E2A5C(s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_8009FEC0(s32, s32, s32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(GameWorldObject *, u32, s32, s32, s32, f32, f32, f32, f32);
void fn_8018B2E8(s32, s32);
u32 fn_8019D630(void);
f32 fn_8019D6A4(void);
f32 fn_8019D704(void);

#define RAND_ANGLE(x) ((f32)(x) * 360.0f * (1.0f / 4096.0f))

/* State 0 moves the camera target and the Game values at 0x1B0C and 0x1B24 towards the given ones by timer9C / 60 of
   the distance per call; both states raise 0x1B10 by `step` up to `limit`. Returns 1 when state 1 reaches the
   limit, else 0. */
s32 fn_80191DDC(Actor91 *e, f32 x, f32 y, f32 z, f32 value1B0C, f32 value1B24, f32 step, f32 limit)
{
    switch (e->state91) {
    case 0:
        GAME->flagsA78 |= 0x02000000;
        GAME->cameraTarget1AF4.x = fn_800EAC80(GAME->cameraTarget1AF4.x, x, e->timer9C, 60.0f);
        GAME->cameraTarget1AF4.y = fn_800EAC80(GAME->cameraTarget1AF4.y, y, e->timer9C, 60.0f);
        GAME->cameraTarget1AF4.z = fn_800EAC80(GAME->cameraTarget1AF4.z, z, e->timer9C, 60.0f);
        GAME->value1B0C = fn_800EAC80(GAME->value1B0C, value1B0C, e->timer9C, 60.0f);
        GAME->value1B24 = fn_800EAC80(GAME->value1B24, value1B24, e->timer9C, 60.0f);
        GAME->value1B10 += step;
        if (GAME->value1B10 >= limit) {
            GAME->value1B10 = limit;
        }
        if (e->timer9C++ > 60) {
            e->timer9C = 0;
            e->state91++;
        }
        break;
    case 1:
        GAME->value1B10 += step;
        if (GAME->value1B10 >= limit) {
            GAME->value1B10 = limit;
            fn_800E2A5C(e->value198);
            fn_800E28FC(0x14000000, 0xFF, 0, 0x40, 0);
            if (GAME->modeC8C == 5 && GAME->modeC8D == 5) {
                fn_8009FEC0(0x6D, 4, 6);
                fn_8009FEC0(0x6E, 4, 6);
                fn_8009FEC0(0x6F, 4, 6);
                fn_8009FEC0(0x70, 4, 6);
                fn_8009FEC0(0x71, 4, 6);
                fn_8009FEC0(0x72, 4, 6);
                fn_8009FEC0(0x78, 4, 6);
                fn_8009FEC0(0x79, 4, 6);
            }
            GAME->flagsA80 &= ~0x38000;
            GAME->flagsA80 &= ~0x400;
            return 1;
        }
        break;
    }
    return 0;
}

/* Starts the list of timed events that fn_801920F4 runs. */
void fn_801920D0(s32 count, TimedEvent *events, s32 flags)
{
    GAME->count524FC = count;
    GAME->events52500 = events;
    GAME->time524F8 = 0;
    GAME->index524F4 = 0;
    GAME->flags524F0 = flags;
}

/* While bit 0x08000000 of flagsA70 is set, counts time524F8 up and passes the current event to fn_8018B2E8 when
   its time comes. Clears the list when the bit is not set or no event is left. */
void fn_801920F4(void)
{
    s32 offset = 0;
    TimedEvent *event;

    if (GAME->flags524F0 & 1) {
        offset = 10;
    }
    if (GAME->flags524F0 & 2) {
        offset = -10;
    }
    if ((GAME->flagsA70 & 0x08000000) && GAME->events52500 != NULL && GAME->index524F4 < GAME->count524FC) {
        event = &GAME->events52500[GAME->index524F4];
        if (GAME->time524F8 == event->time0 + offset) {
            fn_8018B2E8(event->id8, event->value4);
            GAME->index524F4++;
        }
        GAME->time524F8++;
    } else {
        GAME->count524FC = 0;
        GAME->events52500 = NULL;
        GAME->time524F8 = 0;
        GAME->index524F4 = 0;
    }
}

/* Clears the list of timed events. */
void fn_801921D0(void)
{
    GAME->count524FC = 0;
    GAME->events52500 = NULL;
    GAME->time524F8 = 0;
    GAME->index524F4 = 0;
}

/* Creates `count` objects of the given types at `position`, in the entity's group794, with random
   vector58.y, vector58.z, value84 and value88. value70 is -1 for kind 0 and -10 for kind 1. */
void fn_801921F0(GameEntity *entity, s32 kind, GameVec3 *position, s32 *types, s32 count)
{
    s16 i;
    GameWorldObject *object;

    for (i = 0; i < count; i++) {
        GameVec3 pos = *position;

        object = fn_800C513C(types[i], 0, &pos);
        if (object != NULL) {
            fn_800C52FC(object, 0, 0xFE, 0x10, 0, 0.98f, 1.5f, 0.0f, 60.0f);
            object->flags248 |= 0x40000;
            object->group24C = entity->group794;
            object->value88 = RAND_ANGLE((u8)(fn_8019D630() % 6) - 3);
            object->value84 = RAND_ANGLE((s32)(fn_8019D630() & 3) - 2);
            switch (kind) {
            case 0:
                object->vector58.y = (fn_8019D6A4() + 1.0f) * 10.0f;
                object->vector58.z = fn_8019D704() * 10.0f;
                object->value70 = -1.0f;
                break;
            case 1:
                object->vector58.y = (fn_8019D6A4() + 1.0f) * 10.0f;
                object->vector58.z = fn_8019D704() * 10.0f;
                object->value70 = -10.0f;
                break;
            }
        }
    }
}
