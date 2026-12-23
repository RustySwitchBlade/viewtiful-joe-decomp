#include "game.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 pad91[0xA4 - 0x91];
    f32 timerA4;
    u8 padA8[0xB0 - 0xA8];
    f32 valueB0;
    u8 padB4[0xD8 - 0xB4];
    GameEntity *entityD8;
    GameEntity *entityDC;
} Ctl;

/* Fields of Game that game.h does not name. */
typedef struct {
    u8 pad0[0xF1];
    s8 valueF1;
    u8 padF2[0x144 - 0xF2];
    u32 flags144;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

/* A field of GameEntity that game_entity.h does not name: a pointer to a flag word. */
typedef struct {
    u8 pad0[0x304];
    u32 *flags304;
} EntityFlags;

/* The start of the object lbl_80338248 points at. */
typedef struct {
    u32 flags;
    GameVec3 position;
} Overlay8248;

extern Overlay8248 *lbl_80338248;

GameEntity *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8019CF9C(void *);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s32, s32, s32);
void fn_800A0094(s32, s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
s32 fn_80129D10(s32, s32);
s32 fn_80005378(s32, s32, f32);
void fn_8019D768(GameVec3, GameVec3 *);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_8018A744(void *, s32);

/* A sequence keyed on the controller's state: state 0 creates two objects; states 1 to 4 wait for a
   flag, for the second object's y to come down to a limit, for the first object's state and for the
   timer. The last one clears the controller and creates one more object, or five when valueF1 is
   above 1. */
void fn_8014D544(Ctl *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *a = e->entityD8;
    GameEntity *b = e->entityDC;

    if (GAME_WORDS->flags144 & 0x10000000) {
        fn_8019CF9C(e);
        return;
    }
    switch (e->state90) {
    case 0:
        e->entityD8 = fn_800F47C8(-1, 0x40007, 0x21, 0, 9, 0.0f, 175.0f, 7480.0f, 3600.0f, 0x1000202, 0);
        e->entityDC = b = fn_8009F3C4(-1, 0x10160007, 0x92, 1, 9, 0.0f, 0.0f, 6970.0f, 3250.0f, 0x1000202, 0xFF, 0);
        e->valueB0 = b->position184.y;
        if (b != NULL) {
            b->value190 = 3.1415927f;
        }
        e->state90++;
        break;
    case 1:
        if (lbl_803381B0->flagsA90 & 0x08000000) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x86, 3, 4);
            fn_8009FEC0(0x21, 4, 6);
            fn_8009FEC0(0xB6, 4, 6);
            fn_8009FEC0(0x92, 3, 6);
            fn_8009FEC0(0x98, 3, 6);
            fn_800A0094(0x22D, 6);
            fn_800A0094(0x296, 6);
            if (((EntityFlags *)b)->flags304 != NULL) {
                *((EntityFlags *)b)->flags304 &= ~0x04000000;
            }
            b->flags8C &= ~0x00020000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(1227.0f, 6999.0f, 1246.0f, -0.2f, 4.78f, 310.0f);
            fn_80005378(2, 0x14, 20.0f);
            fn_80129D10(1, 0x1A);
            e->timerA4 = 0.0f;
            e->state90++;
        }
        break;
    case 2: {
        GameVec3 position = player->vector19C;

        position.y += 100.0f;
        lbl_80338248->flags |= 1;
        fn_8019D768(position, &lbl_80338248->position);
        lbl_803381B0->flagsA98 |= 0x100;
        b->position184.y -= 1.0f;
        if (b->position184.y < 6895.0f) {
            b->position184.y = 6895.0f;
            lbl_80338248->flags &= ~1;
            lbl_803381B0->flagsA98 &= ~0x100;
            lbl_803381B0->flagsA80 |= 0xC0000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(1191.0f, 7249.0f, 1572.0f, 0.39f, 3.87f, 660.0f);
            fn_800FE8C0(a, 1, 1);
            e->state90++;
        }
        break;
    }
    case 3:
        if (a->kind90 == 1 && a->state91 == 0) {
            e->timerA4 = 0.0f;
            e->state90++;
        }
        break;
    case 4:
        e->timerA4 += 1.0f;
        if (e->timerA4 >= 30.0f) {
            fn_8018A744(e, 0);
            fn_8019CF9C(e);
            if (GAME_WORDS->valueF1 > 1) {
                fn_8009F3C4(-1, 0x10140007, 0x86, 0, 9, 0.0f, 0.0f, 8150.0f, 2790.0f, 0x1000202, 0xFF, 0);
                fn_8009F3C4(-1, 0x10140007, 0x86, 1, 9, 0.0f, 0.0f, 8150.0f, 3070.0f, 0x1000202, 0xFF, 0);
                fn_8009F3C4(-1, 0x10140007, 0x86, 0, 9, 0.0f, 0.0f, 8150.0f, 3340.0f, 0x1000202, 0xFF, 0);
                fn_8009F3C4(-1, 0x10140007, 0x86, 1, 9, 0.0f, 0.0f, 8150.0f, 3860.0f, 0x1000202, 0xFF, 0);
            }
            fn_800F47C8(-1, 0x40007, 0xCD, 0, 9, 0.0f, 400.0f, 7720.0f, 2500.0f, 0x1000202, 0);
        }
        break;
    }
}
