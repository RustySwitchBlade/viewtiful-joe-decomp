#include "game.h"

#define PLAYER ((Actor *)&lbl_802C6280)

/* The entity fields this function touches, by offset. */
typedef struct Actor {
    u8 pad0[0x92];
    u8 state92;
    u8 pad93[0xA2 - 0x93];
    u16 timerA2;
    u8 padA4[0xCC - 0xA4];
    u8 countCC;
    u8 padCD[0x19C - 0xCD];
    GameVec3 vector19C;
} Actor;

/* The words a sprite keeps at 0x114. */
typedef struct {
    u8 pad0[0x14];
    GameVec3 position14;
    u8 pad20[0x2C - 0x20];
    f32 value2C;
} SpriteWords;

/* A sprite (fn_800C5228). */
typedef struct {
    u8 pad0[0x7C];
    f32 value7C;
    u8 pad80[0x98 - 0x80];
    f32 value98;
    u8 pad9C[0xD0 - 0x9C];
    u32 flagsD0;
    u8 padD4[0x114 - 0xD4];
    SpriteWords words114;
    u8 pad144[0x22C - 0x144];
    u32 flags22C;
} Sprite;

void fn_8019D768(GameVec3, GameVec3 *);
Sprite *fn_800C5228(s32, s32, GameVec3 *, s32);
s32 fn_80129D10(s32, s32);

/* With countCC 0 and state92 1, counts timerA2 down; below 0 it creates sprite 0x9A at the y
   fn_8019D768 gives for the player's vector19C raised by 50, and sets the timer to 30. With countCC 1 it
   only steps countCC. */
void fn_80193C44(Actor *e) {
    GameVec3 base;
    GameVec3 pos;
    Actor *player;
    Sprite *s;

    memset(&base, 0, sizeof(GameVec3));
    memset(&pos, 0, sizeof(GameVec3));
    player = PLAYER;
    switch (e->countCC) {
    case 0:
        if (e->state92 == 1 && (--e->timerA2 & 0x8000)) {
            pos = player->vector19C;
            pos.y += 50.0f;
            fn_8019D768(pos, &pos);
            s = fn_800C5228(0x9A, 0x28, &pos, 3);
            if (s != NULL) {
                SpriteWords *w = &s->words114;
                base.y = pos.y;
                pos = base;
                pos.x += 128.0f;
                w->position14 = pos;
                w->value2C = 30.0f;
                s->value98 = 0.3f;
                w->position14.z = 1.0f;
                s->value7C = 2048.0f;
                s->flagsD0 |= 0x4000;
                e->timerA2 = 30;
                s->flags22C |= 0x40000;
                fn_80129D10(0, 0xAC);
            }
        }
        break;
    case 1:
        e->countCC++;
        break;
    }
}
