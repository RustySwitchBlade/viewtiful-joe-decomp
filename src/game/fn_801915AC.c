#include "game.h"

typedef struct StageCtl {
    u8 pad0[0x92];
    u8 state92;
    u8 state93;
    u8 pad94[0x9C - 0x94];
    s16 index9C;
    s16 index9E;
    u8 padA0[0xA2 - 0xA0];
    s16 timerA2;
    u8 padA4[0x158 - 0xA4];
    s32 object158;
    u8 pad15C[0x198 - 0x15C];
    s32 slot198;
} StageCtl;

/* The entity as this function sees it; game_entity.h does not name flags2C4 and value2C8. */
typedef struct Actor {
    u8 pad0[0x2C4];
    u32 flags2C4;
    s16 value2C8;
} Actor;

/* Fields of Game this function uses; game.h names stageC8C modeC8C. */
typedef struct GameWords {
    Actor *actor0;
    u8 pad4[0xC8C - 0x4];
    s8 stageC8C;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

/* In StageSpan and StageObject the first member is used when fn_80192A6C() returns 0, the second otherwise. */
typedef struct StageSpan {
    s32 length0, length4;
    s32 value8;
} StageSpan;

typedef struct StageObject {
    s32 id0, id4;
} StageObject;

typedef struct StageEvent {
    s32 time0;
    s32 value4;
    s32 id8;
} StageEvent;

typedef struct StageEventList {
    s32 count;
    StageEvent *events;
} StageEventList;

typedef struct StageEntry {
    s16 count;
    StageSpan *spans;
    StageObject *objectIds;
    StageEventList *eventLists;
    s32 value10;
} StageEntry;

extern StageEntry lbl_8024A1C8[];

s32 fn_800C5228(s32, s32, GameVec3 *, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
void fn_8012A368(s32);
void fn_8012A478(void);
s32 fn_8012A4B0(void);
void fn_8018B2E8(s32, s32);
s32 fn_80192A6C(void);
void fn_8019CAC0(s32);

/* Steps through the parts (index9C) of the current stage's entry in lbl_8024A1C8, each in four steps (state93):
   create its object, wait, issue its timed events until its length runs out, remove the object. Returns 1 when
   the last part is over, or the first if fn_80192A6C() is not 0; that part's object is not removed here. */
s32 fn_801915AC(StageCtl *e, s32 flags) {
    GameVec3 position = { 256.0f, 224.0f, 0.0f };
    Actor *actor = (Actor *)&lbl_802C6280;
    StageEntry *entry = &lbl_8024A1C8[GAME_WORDS->stageC8C];
    StageSpan *span;

    switch (e->state92) {
    case 0:
        e->index9C = 0;
        e->state92++;
        e->state93 = 0;
        break;
    case 1:
        switch (e->state93) {
        case 0: {
            s32 id;

            lbl_803381B0->flagsA80 |= 0x40;
            if (fn_80192A6C() == 0) {
                id = entry->objectIds[e->index9C].id0;
            } else {
                id = entry->objectIds[e->index9C].id4;
            }
            if (id != 0) {
                e->object158 = fn_800C5228(id, 2, &position, 0x415);
            }
            fn_800E2A5C(e->slot198);
            fn_800E28FC(0x14000000, 0xFF, 0, 0x40, 0);
            if (!(flags & 2)) {
                fn_8012A478();
            }
            e->timerA2 = 0;
            e->state93++;
            break;
        }
        case 1:
            if ((flags & 2) || fn_8012A4B0() != 0) {
                s32 delay = 0;

                if (e->index9C == 0) {
                    delay = 60;
                }
                if (e->timerA2++ > delay) {
                    span = &entry->spans[e->index9C];
                    if (span->value8 != 0) {
                        fn_8012A368(span->value8);
                    }
                    e->index9E = 0;
                    e->timerA2 = 0;
                    e->state93++;
                }
            }
            break;
        case 2: {
            StageEventList *list = &entry->eventLists[e->index9C];
            s32 length;

            if (e->index9E < list->count) {
                StageEvent *event = &list->events[e->index9E];

                if (e->timerA2 == event->time0 + 10) {
                    fn_8018B2E8(event->id8, event->value4);
                    e->index9E++;
                }
            }
            e->timerA2++;
            span = &entry->spans[e->index9C];
            if (fn_80192A6C() == 0) {
                length = span->length0;
            } else {
                length = span->length4;
            }
            if (e->timerA2 >= length - 0x40) {
                actor->value2C8 = 5;
                GAME_WORDS->actor0->value2C8 = 5;
                actor->flags2C4 &= ~0x40000;
                GAME_WORDS->actor0->flags2C4 &= ~0x40000;
                e->slot198 = fn_800E28FC(0x4000000, 0, 0xFF, 0x40, 0);
                if (fn_80192A6C() == 0 && e->index9C < entry->count - 1) {
                    e->index9C++;
                    e->state93++;
                } else {
                    e->state92++;
                }
            }
            break;
        }
        case 3:
            if (fn_800E2A20(e->slot198) != 0) {
                fn_8019CAC0(e->object158);
                lbl_803381B0->flagsA80 |= 0xC0040;
                e->state93 = 0;
            }
            break;
        }
        break;
    case 2:
        if (fn_800E2A20(e->slot198) != 0) {
            return 1;
        }
        break;
    }
    return 0;
}
