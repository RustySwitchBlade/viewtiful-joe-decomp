/* One save slot on the save/load screen (fn_8011A884): the slot's number, stage, date and time,
   difficulty and the two-digit count at +0x8F, drawn at height y. Its pool is
   0x80204A2C..0x80204B90. */
#include "game.h"

typedef s64 OSTime;

typedef struct {
    s32 seconds;
    s32 minutes;
    s32 hours;
    s32 day;
    s32 month;
    s32 year;
    s32 weekDay;
    s32 yearDay;
    s32 milliseconds;
    s32 microseconds;
} CalendarTime;

/* A text label: the pieces fn_8011B688 creates. */
typedef struct {
    void *parts[15];
} Label;

/* A sprite (fn_800C5228). */
typedef struct {
    u8 pad0[0x98];
    f32 value98;
    u8 pad9C[0xA8 - 0x9C];
    f32 redA8;
    f32 greenAC;
    f32 blueB0;
} Sprite;

/* The summary of one save slot. */
typedef struct {
    OSTime time;
    u8 pad8[4];
    s8 valueC;
    s8 valueD;
    s8 stageE;
    s8 valueF;
    u32 flags10;
    u8 pad14[0x29 - 0x14];
    s8 value29;
    u8 pad2A[0x8F - 0x2A];
    s8 count8F;
    s8 value90;
} SaveInfo;

typedef struct {
    u8 pad0[0xE];
    s16 valueE;
} CardWork;

extern CardWork *lbl_80338100;
/* Matching aid: the flag word is read as a struct member so that the compiler keeps the load after
   the Sprite stores before it (docs/TECHNIQUES.md). */
typedef struct {
    u32 word;
} GlobalFlags;
#define GLOBAL_FLAGS (*(GlobalFlags *)&lbl_803381B4)
extern Label lbl_802C7260[];
extern Label lbl_802C729C[];
extern Label lbl_802C72D8[];
extern u16 lbl_8023AFBC[];
extern u16 lbl_8023AFC4[];

int sprintf(char *, const char *, ...);
void OSTicksToCalendarTime(OSTime ticks, CalendarTime *ct);
OSTime OSCalendarTimeToTicks(CalendarTime *ct);
Sprite *fn_800C5228(s32, s32, GameVec3 *, s32);
void fn_8011B688(const char *text, s32 x, s32 y, s32 kind, f32 scale, Label *label);
void fn_8011B53C(Label *label, f32 r, f32 g, f32 b, f32 a);

/* The last constant of fn_8011A63C (fn_8011A63C.c): it ends 4 mod 8 right before this pool, so it
   is defined here to keep the pool's doubles aligned as in the original. */
const f32 lbl_80204A28 __attribute__((section(".rodata"))) = 415.0f;

#define SET_COLOR(o, c) ((o)->redA8 = (o)->greenAC = (o)->blueB0 = (c))

void fn_8011A884(SaveInfo *s, f32 y, s32 sel)
{
    GameVec3 pos;
    char text[16];
    CalendarTime ct;
    Sprite *o1;
    Sprite *o2;
    Sprite *o3;
    Sprite *o4;
    Sprite *o5;
    Sprite *o6;
    Sprite *o7;
    Sprite *o8;
    Sprite *o9;
    Sprite *o10;
    Sprite *o11;
    Sprite *o12;
    u32 c;
    s32 a;
    s32 b;
    s32 d;
    s32 id;
    s32 slot;

    if (lbl_80338100->valueE != 0 && sel != 0) {
        sel = 2;
    }
    if (sel == 0) {
        c = 0x2D;
    } else if (sel == 1) {
        c = 0xFF;
    } else {
        c = 0x5A;
    }
    if (s->valueC < 0) {
        slot = 0;
    } else {
        slot = s->valueC;
    }
    pos.x = 257.0f;
    pos.y = y + 84.0f;
    pos.z = 0.0f;
    o1 = fn_800C5228(slot + 0x1C7, 0, &pos, 0x13);
    SET_COLOR(o1, c);
    pos.x = s->valueD * 41 + 102;
    pos.y = 408.0f;
    pos.z = 0.0f;
    id = 0x1A8;
    if (sel != 0) {
        id = 0x1B2;
    }
    fn_800C5228(id + s->valueD, 0, &pos, 0xF);
    pos.x = 31.0f;
    pos.y = y + 108.0f;
    pos.z = 0.0f;
    o2 = fn_800C5228(0x1A5, 0, &pos, 0x12);
    SET_COLOR(o2, c);
    pos.x = 62.0f;
    pos.y = y + 105.0f;
    pos.z = 0.0f;
    if (sel != 0) {
        o3 = fn_800C5228(s->valueD + 0x1B2, 0, &pos, 0x11);
        SET_COLOR(o3, c);
    } else {
        o4 = fn_800C5228(s->valueD + 0x1A8, 0, &pos, 0x11);
        SET_COLOR(o4, c);
    }
    if (!(s->valueC & 0x80)) {
        OSTicksToCalendarTime(s->time, &ct);
        sprintf(text, "%02d/%02d/%04d/", ct.month + 1, ct.day, ct.year);
        fn_8011B688(text, 0x96, (s32)(y + 62.0f), 0x12, 0.2f, lbl_802C7260);
        sprintf(text, "%02d:%02d", ct.hours, ct.minutes);
        fn_8011B688(text, 0x122, (s32)(y + 62.0f), 0x12, 0.2f, lbl_802C729C);
        if (sel == 0) {
            fn_8011B53C(lbl_802C7260, 43.0f, 38.0f, 14.0f, 255.0f);
            fn_8011B53C(lbl_802C729C, 43.0f, 38.0f, 14.0f, 255.0f);
        } else if (sel == 1) {
            fn_8011B53C(lbl_802C7260, 250.0f, 221.0f, 85.0f, 255.0f);
            fn_8011B53C(lbl_802C729C, 250.0f, 221.0f, 85.0f, 255.0f);
        } else if (sel == 2) {
            fn_8011B53C(lbl_802C7260, 87.0f, 77.0f, 29.0f, 255.0f);
            fn_8011B53C(lbl_802C729C, 87.0f, 77.0f, 29.0f, 255.0f);
        }
        s->time = OSCalendarTimeToTicks(&ct);
        {
            s32 table[45] = {
                444, 470, 459, 477, 934,
                445, 471, 460, 478, 935,
                446, 472, 461, 479, 936,
                447, 473, 462, 480, 937,
                448, 474, 463, 481, 938,
                449, 475, 464, 464, 939,
                450, 476, 483, 465, 940,
                450, 476, 459, 483, 940,
                450, 476, 459, 483, 940,
            };

            if (s->stageE == 5) {
                a = table[5 * 5 + (s->valueF != 1)];
                b = table[5 * 5 + (s->valueF != 1) + 2];
            } else if (s->stageE == 0) {
                a = table[0 * 5 + (s->valueF != 0 && s->valueF != 4)];
                b = table[0 * 5 + (s->valueF != 0 && s->valueF != 4) + 2];
            } else {
                a = table[s->stageE * 5 + (s->valueF != 0)];
                b = table[s->stageE * 5 + (s->valueF != 0) + 2];
            }
            d = table[s->stageE * 5 + 4];
            if (s->stageE == 0) {
                if (s->value90 == 6) {
                    if (s->valueF == 0 || s->valueF == 4) {
                        a = 0x3AD;
                    } else {
                        a = 0x3AE;
                    }
                } else if (s->value90 == 8) {
                    if (s->valueF == 0 || s->valueF == 4) {
                        a = 0x3B1;
                    } else {
                        a = 0x3B2;
                    }
                } else if (s->value90 == 7) {
                    if (s->valueF == 0 || s->valueF == 4) {
                        a = 0x3B5;
                    } else {
                        a = 0x3B6;
                    }
                }
            } else if (s->stageE == 6) {
                if (s->value90 == 6) {
                    a = s->valueF == 0 ? 0x3AF : 0x3B0;
                } else if (s->value90 == 8) {
                    a = s->valueF == 0 ? 0x3B3 : 0x3B4;
                } else if (s->value90 == 7) {
                    a = s->valueF == 0 ? 0x3B7 : 0x3B8;
                }
            }
            pos.x = 160.0f;
            pos.y = y + 98.0f;
            pos.z = 0.0f;
            o5 = fn_800C5228(d, 0, &pos, 0x12);
            if (s->value90 == 0 ? (s->flags10 & 0x10000) != 0
                : s->value90 == 6 ? (s->flags10 & 0x20000) != 0
                : s->value90 == 7 ? (s->flags10 & 0x80000) != 0
                : s->value90 == 8 && (s->flags10 & 0x40000) != 0) {
                o5->blueB0 = o5->redA8 = c;
                o5->greenAC = (s32)(c >> 1);
            } else {
                SET_COLOR(o5, c);
            }
            pos.x = 403.0f;
            pos.y = y + 85.0f;
            pos.z = 0.0f;
            o6 = fn_800C5228(b, 0, &pos, 0x12);
            SET_COLOR(o6, c);
            if (!(GLOBAL_FLAGS.word & 0x80000) || (s->flags10 & 0xFFFF) != 0xFFFF) {
                pos.x = 245.0f;
                pos.y = y + 98.0f;
                pos.z = 0.0f;
                o7 = fn_800C5228(a, 0, &pos, 0x12);
                SET_COLOR(o7, c);
            } else {
                pos.x = 245.0f;
                pos.y = y + 98.0f;
                pos.z = 0.0f;
                o8 = fn_800C5228(0x3EB, 0, &pos, 0x12);
                SET_COLOR(o8, c);
            }
            sprintf(text, "%02d", s->count8F);
            fn_8011B688(text, 0x1D4, (s32)(y + 102.0f), 0x12, 0.3f, lbl_802C72D8);
            if (sel == 0) {
                fn_8011B53C(lbl_802C72D8, 43.0f, 38.0f, 14.0f, 255.0f);
            } else if (sel == 1) {
                fn_8011B53C(lbl_802C72D8, 250.0f, 221.0f, 85.0f, 255.0f);
            } else {
                fn_8011B53C(lbl_802C72D8, 87.0f, 77.0f, 29.0f, 255.0f);
            }
            pos.x = 107.0f;
            pos.y = y + 98.0f;
            pos.z = 0.0f;
            o9 = fn_800C5228(lbl_8023AFBC[s->valueC], 0, &pos, 0x12);
            SET_COLOR(o9, c);
            pos.x = 44.0f;
            pos.y = y + 78.0f;
            pos.z = 0.0f;
            o10 = fn_800C5228(lbl_8023AFC4[s->value29], 0, &pos, 0x12);
            SET_COLOR(o10, c);
            if (s->flags10 & 0x10000000) {
                pos.x = 107.0f;
                pos.y = y + 62.0f;
                pos.z = 0.0f;
                o11 = fn_800C5228(0x1A6, 0, &pos, 0x12);
                SET_COLOR(o11, c);
            }
            if (s->count8F != 0) {
                pos.x = 474.0f;
                pos.y = y + 65.0f;
                pos.z = 0.0f;
                o12 = fn_800C5228(0x121, 0, &pos, 0x12);
                o12->value98 = 0.7f;
                SET_COLOR(o12, c);
            }
        }
    }
}
