#include "game.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 pad92[0xA4 - 0x92];
    f32 timerA4;
    u8 padA8[0xDC - 0xA8];
    GameEntity *entityDC;
    GameEntity *entityE0;
} Ctl;

/* A field of Game that game.h does not name. */
typedef struct {
    u8 pad0[0xF4];
    u32 flagsF4;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

/* The start of the object lbl_80338248 points at. */
typedef struct {
    u32 flags;
    GameVec3 position;
} Overlay8248;

extern Overlay8248 *lbl_80338248;
extern GameEntity lbl_802C6280;

void fn_800FE8C0(GameEntity *, s32, s32);
int fn_80129E1C(GameEntity *, int, int);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s32, s32, s32);
void fn_800A0094(s32, s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_8019D768(GameVec3, GameVec3 *);
void fn_8018A744(void *, s32);

/* A sequence keyed on the controller's state91. State 0 waits for flag 0x20000000 of either object,
   or for flag 0x40000000 of both and bit 2 of flagsF4, and passes both objects to fn_800FE8C0.
   States 10 and 20 then count timerA4 to 60 and go back to state 0; state 10 also advances state90. */
void fn_80146A8C(Ctl *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *a = e->entityDC;
    GameEntity *b = e->entityE0;

    switch (e->state91) {
    case 0:
        if ((a->flagsA14 & 0x20000000) || (b->flagsA14 & 0x20000000)) {
            fn_800FE8C0(a, 1, 2);
            fn_800FE8C0(b, 1, 2);
            fn_80129E1C(a, 4, 5);
            fn_8018A344(3, 3);
            fn_8009FEC0(0x9F, 3, 6);
            fn_8009FEC0(0xCE, 4, 6);
            fn_8009FEC0(0xC6, 4, 6);
            fn_800A0094(0x11C, 6);
            fn_800A0094(0x11F, 6);
            fn_800050EC(0, 0, 0);
            if (lbl_803381B0->modeC8C == 4) {
                fn_80004FF8(7111.0f, -4590.0f, 11350.0f, 0.01f, 5.1f, 300.0f);
            } else {
                fn_80004FF8(2326.0f, -4610.0f, 11380.0f, 0.08f, 5.17f, 240.0f);
            }
            e->timerA4 = 0.0f;
            e->state91 = 20;
        } else if ((a->flagsA14 & 0x40000000) && (b->flagsA14 & 0x40000000) && (GAME_WORDS->flagsF4 & 4)) {
            fn_800FE8C0(a, 1, 3);
            fn_800FE8C0(b, 1, 3);
            fn_80129E1C(a, 5, 5);
            fn_8018A344(3, 3);
            fn_8009FEC0(0x9F, 3, 6);
            fn_8009FEC0(0xCE, 4, 6);
            fn_8009FEC0(0xC6, 4, 6);
            fn_800A0094(0x11C, 6);
            fn_800A0094(0x11F, 6);
            fn_800050EC(0, 0, 0);
            if (lbl_803381B0->modeC8C == 4) {
                fn_80004FF8(7111.0f, -4590.0f, 11350.0f, 0.01f, 5.1f, 300.0f);
            } else {
                fn_80004FF8(2326.0f, -4610.0f, 11380.0f, 0.08f, 5.17f, 240.0f);
            }
            e->timerA4 = 0.0f;
            e->state91 = 10;
        }
        break;
    case 10: {
        GameVec3 position = player->vector19C;

        position.y += 100.0f;
        lbl_80338248->flags |= 1;
        fn_8019D768(position, &lbl_80338248->position);
        lbl_803381B0->flagsA98 |= 0x100;
        e->timerA4 += 1.0f;
        if (e->timerA4 >= 60.0f) {
            lbl_80338248->flags &= ~1;
            lbl_803381B0->flagsA98 &= ~0x100;
            e->state91 = 0;
            e->state90++;
        }
        break;
    }
    case 20:
        e->timerA4 += 1.0f;
        if (e->timerA4 >= 60.0f) {
            fn_8018A744(e, 0);
            e->state91 = 0;
        }
        break;
    }
}
