/* Counts the controller's timer9E down. When it goes below 0, creates one of three sprites
   (0x9A without `follow`; 0x9B, or 0xC4 while the pad's triggerLeft is over 0x50) and restarts the
   timer; with triggerLeft over 0x50 a fourth, 0xC5, is created when the timer is at 0x1D. */
#include "game.h"

/* The controller's fields this function uses. */
typedef struct {
    u8 pad0[0x93];
    u8 sub93;
    u8 pad94[0x9E - 0x94];
    s16 timer9E;
    u8 padA0[0x15C - 0xA0];
    struct Sprite *sprite15C;
    struct Sprite *sprite160;
    struct Sprite *sprite164;
    struct Sprite *sprite168;
} Ctl;

/* The player's vector at 0x19C. */
typedef struct {
    u8 pad0[0x19C];
    GameVec3 vector19C;
} Actor;
#define PLAYER ((Actor *)&lbl_802C6280)

/* The words a sprite keeps at 0x114. */
typedef struct {
    u8 pad0[0x14];
    GameVec3 position14;
    u8 pad20[0x2C - 0x20];
    f32 value2C;
} SpriteWords;

/* A sprite (fn_800C5228). */
typedef struct Sprite {
    u8 pad0[0x7C];
    f32 value7C;
    u8 pad80[0x98 - 0x80];
    f32 value98;
    f32 value9C;
    u8 padA0[0xB4 - 0xA0];
    f32 valueB4;
    u8 padB8[0xD0 - 0xB8];
    u32 flagsD0;
    u8 padD4[0x114 - 0xD4];
    SpriteWords words114;
    u8 pad144[0x22C - 0x144];
    u32 flags22C;
} Sprite;

/* Controller input block at lbl_8026E940 (as in fn_80195D0C.c). */
typedef struct {
    u8 pad0[4];
    u8 triggerLeft;
    u8 pad5[0x14 - 0x5];
    u32 held;
} PadState;
extern PadState lbl_8026E940;

void fn_8019D768(GameVec3, GameVec3 *);
Sprite *fn_800C5228(s32, s32, GameVec3 *, s32);
s32 fn_80129D10(s32, s32);

void fn_80196F44(Ctl *e, s32 follow) {
    GameVec3 base;
    GameVec3 pos;
    Actor *p = PLAYER;
    PadState *pad;
    Sprite *s;

    memset(&base, 0, sizeof(GameVec3));
    memset(&pos, 0, sizeof(GameVec3));
    pad = &lbl_8026E940;
    s = NULL; /* never read; the original keeps this zero for the store to timer9E below */
    e->timer9E--;
    if (follow != 0) {
        if (pad->triggerLeft > 0x50 && e->sub93 < 0x50 && e->timer9E < 0x1D) {
            e->timer9E = 0;
        }
        e->sub93 = pad->triggerLeft;
        if (pad->triggerLeft > 0x50) {
            if (e->timer9E < 0) {
                pos = p->vector19C;
                pos.y += 50.0f;
                fn_8019D768(pos, &pos);
                s = fn_800C5228(0xC4, 0x28, &pos, 3);
                if (s != NULL) {
                    SpriteWords *w = &s->words114;
                    pos = base;
                    pos.x += 128.0f;
                    pos.y += 128.0f;
                    w->position14 = pos;
                    w->value2C = 30.0f;
                    s->value98 = 0.3f;
                    w->position14.z = 2.0f;
                    s->value9C = 0.1f;
                    s->valueB4 *= 0.97f;
                    s->flags22C |= 0x40000;
                    e->timer9E = 60;
                    e->sprite15C = s;
                    fn_80129D10(0, 0xAC);
                }
            }
            if (e->timer9E == 0x1D) {
                pos = p->vector19C;
                pos.y += 50.0f;
                fn_8019D768(pos, &pos);
                s = fn_800C5228(0xC5, 0x28, &pos, 3);
                if (s != NULL) {
                    SpriteWords *w = &s->words114;
                    pos = base;
                    pos.x += 128.0f;
                    pos.y += 128.0f;
                    w->position14 = pos;
                    w->value2C = 30.0f;
                    s->value98 = 0.3f;
                    w->position14.z = 2.0f;
                    s->value9C = 0.08f;
                    s->valueB4 *= 0.97f;
                    s->flags22C |= 0x40000;
                    e->sprite160 = s;
                    fn_80129D10(0, 0xAC);
                }
            }
        } else if (e->timer9E < 0) {
            pos = p->vector19C;
            pos.y += 50.0f;
            fn_8019D768(pos, &pos);
            s = fn_800C5228(0x9B, 0x28, &pos, 3);
            if (s != NULL) {
                SpriteWords *w = &s->words114;
                pos = base;
                pos.x += 128.0f;
                pos.y += 128.0f;
                w->position14 = pos;
                w->value2C = 30.0f;
                s->value98 = 0.3f;
                w->position14.z = 1.0f;
                s->flags22C |= 0x40000;
                e->timer9E = 30;
                e->sprite164 = s;
                fn_80129D10(0, 0xAC);
            }
        }
    } else if (e->timer9E < 0) {
        pos = p->vector19C;
        pos.y += 50.0f;
        fn_8019D768(pos, &pos);
        s = fn_800C5228(0x9A, 0x28, &pos, 3);
        if (s != NULL) {
            SpriteWords *w = &s->words114;
            pos = base;
            pos.x += 128.0f;
            pos.y += 128.0f;
            w->position14 = pos;
            w->value2C = 30.0f;
            s->value98 = 0.3f;
            w->position14.z = 1.0f;
            s->flagsD0 |= 0x4000;
            s->value7C = 2048.0f;
            s->value9C = 0.08f;
            s->valueB4 *= 0.97f;
            s->flags22C |= 0x40000;
            e->timer9E = 30;
            e->sprite168 = s;
            fn_80129D10(0, 0xAC);
        }
    }
}
