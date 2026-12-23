#include "game.h"

/* The controller's fields this function uses. */
typedef struct {
    u8 pad0[0x91];
    u8 state91;
    u8 state92;
    u8 pad93[0xA0 - 0x93];
    s16 timerA0;
    u8 padA2[0xCD - 0xA2];
    u8 stateCD;
} Ctl;

/* The entity field this function uses. */
typedef struct {
    u8 pad0[0x104];
    f32 value104;
} Actor;
#define PLAYER ((Actor *)&lbl_802C6280)

/* A word of Game that game.h does not name. */
typedef struct {
    u8 pad0[0xA88];
    u32 flagsA88;
} GameWords;
#define GAME lbl_803381B0
#define GW ((GameWords *)lbl_803381B0)

Actor *fn_8009F844(s32);
void fn_800FE8C0(Actor *, s32, s32);
s32 fn_800E348C(Actor *, s32, s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_800A1B68(s32);

/* A controller's sequence, keyed on its state92: waits on timerA0 and on stateCD, sets and clears bits
   0x02800000 of flagsA80 in Game, and advances state91 at the end. The two vectors in case 1 are filled
   in but never read; the original stores them too. */
void fn_80195848(Ctl *e) {
    Actor *p = PLAYER;
    Actor *o;

    switch (e->state92) {
    case 0:
        fn_800FE8C0(p, 1, 0);
        e->timerA0 = 0x50;
        e->state92++;
        break;
    case 1:
        o = fn_8009F844(0);
        if (o != NULL && --e->timerA0 < 0) {
            GameVec3 a;
            GameVec3 b;

            fn_800E348C(o, 0x2B, 0, 1, 10);
            e->state92++;
            a.x = 0.0f;
            a.y = 30.0f;
            a.z = 0.0f;
            b.x = 30.0f;
            b.y = 0.0f;
            b.z = 60.0f;
            fn_8009F844(0);
        }
        break;
    case 2:
        if (e->stateCD == 0xFF) {
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
            fn_800A1B68(0);
            GAME->flagsA80 |= 0x02800000;
            e->timerA0 = 0x78;
            e->state92++;
        }
        break;
    case 3:
        if (e->timerA0 == 0x74 || e->timerA0 == 0x70 || e->timerA0 == 0x6C) {
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
        }
        if (--e->timerA0 < 0) {
            GAME->flagsA80 &= ~0x00800000;
            GAME->flagsA80 &= ~0x02000000;
            o = fn_8009F844(0);
            if (o != NULL) {
                o->value104 = 1.0f;
            }
            p->value104 = 1.0f;
            e->timerA0 = 0x78;
            fn_800FE8C0(p, 6, 0);
            fn_800E348C(p, 0x37, 0, 1, 0xF);
            e->state92++;
        }
        break;
    case 4:
        if (e->timerA0 == 0x1E) {
            GW->flagsA88 |= 0x200000;
        }
        if (--e->timerA0 < 0) {
            e->state91++;
        }
        break;
    }
}
