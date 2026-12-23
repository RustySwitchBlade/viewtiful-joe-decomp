#include "game.h"

/* The controller's field this function uses. */
typedef struct {
    u8 pad0[0xA2];
    s16 timerA2;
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
typedef struct {
    u8 pad0[0x98];
    f32 value98;
    u8 pad9C[0xD0 - 0x9C];
    u32 flagsD0;
    u8 padD4[0x114 - 0xD4];
    SpriteWords words114;
    u8 pad144[0x22C - 0x144];
    u32 flags22C;
} Sprite;

#define GAME lbl_803381B0

extern const f32 lbl_8020D628[]; /* 88.0f; defined in fn_8019AB3C.c, whose pool follows it */

void fn_8019D768(GameVec3, GameVec3 *);
Sprite *fn_800C5228(s32, s32, GameVec3 *, s32);
s32 fn_80129D10(s32, s32);

/* Counts the controller's timerA2 down. Below 0 it creates one sprite picked by kind, or the pair
   0xF1 and 0xF0 when kind is 0x80 or Game's flagsAA4 bit is clear, near the player, and sets the
   timer to 30. */
void fn_8019A63C(Ctl *e, s32 kind) {
    GameVec3 base;
    GameVec3 pos;
    Sprite *s;
    Sprite *t;
    Actor *p;

    memset(&base, 0, sizeof(GameVec3));
    s = NULL;
    memset(&pos, 0, sizeof(GameVec3));
    t = NULL;
    p = PLAYER;
    e->timerA2--;
    if (e->timerA2 < 0) {
        pos = p->vector19C;
        pos.y += 50.0f;
        fn_8019D768(pos, &pos);
        if (kind != 0x80 && (GAME->flagsAA4 & 0x01000000)) {
            switch (kind) {
            case 0:
                s = fn_800C5228(0xC4, 0x28, &pos, 3);
                break;
            case 1:
                s = fn_800C5228(0xC5, 0x28, &pos, 3);
                break;
            case 2:
                s = fn_800C5228(0xC3, 0x28, &pos, 3);
                break;
            }
        } else {
            t = fn_800C5228(0xF1, 0x28, &pos, 3);
            s = fn_800C5228(0xF0, 0x28, &pos, 3);
        }
        if (s != NULL) {
            SpriteWords *w = &s->words114;
            base.y = pos.y;
            pos = base;
            pos.y = 100.0f;
            pos.x += 128.0f;
            w->position14 = pos;
            w->value2C = 30.0f;
            s->value98 = 0.3f;
            if (GAME->flagsAA4 & 0x01000000) {
                w->position14.z = 2.0f;
            } else {
                w->position14.z = 1.0f;
            }
            e->timerA2 = 30;
            s->flags22C |= 0x40000;
            fn_80129D10(0, 0xAC);
            if (kind == 0x80) {
                w->position14.z = 1.0f;
            }
        }
        if (t != NULL) {
            SpriteWords *w = &t->words114;
            base.y = pos.y;
            pos = base;
            pos.y = 100.0f;
            pos.x += lbl_8020D628[0];
            w->position14 = pos;
            w->value2C = 30.0f;
            s->value98 = 0.3f; /* the original sets s's value98 here too, not t's */
            if (GAME->flagsAA4 & 0x01000000) {
                w->position14.z = 2.0f;
            } else {
                w->position14.z = 1.0f;
            }
            e->timerA2 = 30;
            t->flags22C |= 0x40000;
            if (kind == 0x80) {
                t->flagsD0 |= 2;
                w->position14.z = 1.0f;
            }
        }
    }
}
