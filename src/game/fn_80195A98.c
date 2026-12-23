#include "game.h"

/* The controller's fields this function uses. */
typedef struct {
    u8 pad0[0xA2];
    s16 indexA2;
    f32 valueA4;
    u8 padA8[0xCD - 0xA8];
    u8 stateCD;
} Ctl;

/* The entity fields this function uses. */
typedef struct {
    u8 pad0[0x108];
    u16 value108;
    u8 pad10A[0x796 - 0x10A];
    u8 value796;
    u8 pad797[0xFAC - 0x797];
    s16 valueFAC;
} Actor;
#define PLAYER ((Actor *)&lbl_802C6280)

/* Controller input words at lbl_8026E940, filled by fn_800F8D7C. */
typedef struct {
    u8 pad0[0x10];
    u32 previous;
    u32 held;
    u32 pressed;
    u32 released;
    u32 repeat;
} PadState;
extern PadState lbl_8026E940;

/* Bytes of Game that game.h does not name. */
typedef struct {
    u8 pad0[0xEC];
    u8 valueEC;
    u8 valueED;
} GameWords;
#define GAME lbl_803381B0
#define GW ((GameWords *)lbl_803381B0)

Actor *fn_8009F844(s32);
u32 fn_8019D630(void);
void fn_800FE8C0(Actor *, s32, s32);
s32 fn_800E348C(Actor *, s32, s32, s32, s32);

/* Steps through five button masks, indexed by the controller's indexA2. State 0 keeps only the current
   mask's bit of the pressed buttons and goes on when it is set. State 1 clears all five input words and
   compares the player's value108 with the second table's entry: if they are equal it waits for value796,
   then goes back to state 0 with the next index, or to state 0xFF after the last one; if not, it goes
   back to state 0 with the same index. */
void fn_80195A98(Ctl *e) {
    u32 buttons[5] = { 0x400, 0x800, 0x800, 0x400, 0x800 };
    s32 values[5] = { 0x18, 0xC, 0xD, 0x19, 0xE };
    Actor *p = PLAYER;
    PadState *pad = &lbl_8026E940;
    Actor *o;

    o = fn_8009F844(0);
    if (o != NULL) {
        o->valueFAC = 400;
        o->valueFAC += (fn_8019D630() & 1) * 200;
    }
    switch (e->stateCD) {
    case 0:
        GW->valueEC = 0xFF;
        GW->valueED = 0xFF;
        GAME->flagsA80 &= ~0x1000;
        o = fn_8009F844(0);
        if (o != NULL) {
            fn_800FE8C0(o, 6, 0);
        }
        pad->held = 0;
        pad->previous = 0;
        pad->released = 0;
        pad->repeat = 0;
        pad->pressed &= buttons[e->indexA2];
        if (pad->pressed & buttons[e->indexA2]) {
            e->stateCD++;
        }
        break;
    case 1:
        pad->pressed = 0;
        pad->held = 0;
        pad->previous = 0;
        pad->released = 0;
        pad->repeat = 0;
        if (p->value108 == values[e->indexA2]) {
            if (p->value796 != 0) {
                e->stateCD = 0;
                e->indexA2++;
                if (e->indexA2 > 4) {
                    e->stateCD = 0xFF;
                    GAME->flagsA80 &= ~0x1000;
                }
            }
        } else {
            fn_800E348C(p, 0x37, 0, 1, 10);
            e->stateCD = 0;
            e->valueA4 = 0.0f;
        }
        break;
    }
}
