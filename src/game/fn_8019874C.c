/* Runs while the controller's valueCC is 0; counts its timer9E down. With the pad's triggerRight over
   0x50, calls fn_80129D10 once with a number picked by Game's value160, creates sprite 0xC4 when
   the timer goes below 0 and 0xC5 when it reaches 30, and masks three pad words to 0xC00.
   Otherwise creates sprite 0x9C when the timer goes below 0 and clears five pad words. */
#include "game.h"

/* The controller's fields this function uses. */
typedef struct {
    u8 pad0[0x9E];
    s16 timer9E;
    u8 padA0[0xCC - 0xA0];
    u8 valueCC;
    u8 padCD[0x15C - 0xCD];
    struct Sprite *sprite15C;
    u8 pad160[0x1A4 - 0x160];
    s16 value1A4;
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
    u8 pad0[0x98];
    f32 value98;
    f32 value9C;
    u8 padA0[0xB4 - 0xA0];
    f32 valueB4;
    u8 padB8[0x114 - 0xB8];
    SpriteWords words114;
    u8 pad144[0x22C - 0x144];
    u32 flags22C;
} Sprite;

/* Controller input block at lbl_8026E940. */
typedef struct {
    u8 pad0[5];
    u8 triggerRight;
    u8 pad6[0x10 - 0x6];
    u32 previous;
    u32 held;
    u32 pressed;
    u32 released;
    u32 repeat;
} PadState;
extern PadState lbl_8026E940;

/* A byte of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x160];
    s8 value160;
} GameBytes;
#define GAME lbl_803381B0

void fn_8019D768(GameVec3, GameVec3 *);
Sprite *fn_800C5228(s32, s32, GameVec3 *, s32);
s32 fn_80129D10(s32, s32);

void fn_8019874C(Ctl *e) {
    GameVec3 base;
    GameVec3 pos;
    Actor *p;
    PadState *pad;
    Sprite *s;

    memset(&base, 0, sizeof(GameVec3));
    memset(&pos, 0, sizeof(GameVec3));
    pad = &lbl_8026E940;
    p = PLAYER;
    if (e->valueCC == 0) {
        e->timer9E--;
        if (pad->triggerRight > 0x50) {
            if (e->value1A4 == 0) {
                e->value1A4 = 1;
                switch (((GameBytes *)GAME)->value160) {
                case 0:
                    fn_80129D10(1, 0x23);
                    break;
                case 6:
                    fn_80129D10(1, 0x11);
                    break;
                case 7:
                    fn_80129D10(1, 0x13);
                    break;
                case 8:
                    fn_80129D10(1, 0x15);
                    break;
                }
            }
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
            if (e->timer9E == 30) {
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
                    e->sprite15C = s;
                    fn_80129D10(0, 0xAC);
                }
            }
            GAME->flagsA98 |= 0x40;
            GAME->flagsA98 &= ~0x100;
            pad->held &= 0xC00;
            pad->previous &= 0xC00;
            pad->pressed &= 0xC00;
        } else {
            GAME->flagsA98 &= ~0x40;
            GAME->flagsA98 &= ~0x00800000;
            GAME->flagsA98 |= 0x100;
            if (e->timer9E < 0) {
                pos = p->vector19C;
                pos.y += 50.0f;
                fn_8019D768(pos, &pos);
                s = fn_800C5228(0x9C, 0x28, &pos, 3);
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
                    e->sprite15C = s;
                    fn_80129D10(0, 0xAC);
                }
            }
            pad->held = 0;
            pad->previous = 0;
            pad->released = 0;
            pad->repeat = 0;
            pad->pressed = 0;
        }
    }
}
