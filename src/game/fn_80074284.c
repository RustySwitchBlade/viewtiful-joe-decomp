#include "game.h"

#define GAME ((GameView *)lbl_803381B0)

/* The game fields used here. */
typedef struct GameView {
    u8 pad0[0x148];
    u32 bits148[1];
    u8 pad14C[0xAF0 - 0x14C];
    u32 bitsAF0[1];
    u8 padAF4[0xC8C - 0xAF4];
    u8 modeC8C;
} GameView;

/* The object fn_80074284 updates; only the fields used here. */
typedef struct Object {
    u8 pad0[0x68];
    f32 z;              /* 0x68 */
    u8 pad6C[0x92 - 0x6C];
    u8 state92;
    u8 state93;
    u8 state94;
    u8 state95;
    u8 pad96[0x9C - 0x96];
    s16 timer9C;
    u8 pad9E[0xA2 - 0x9E];
    s16 countA2;
    u8 padA4[0x26C - 0xA4];
    f32 speed26C;
    u8 pad270[0x2D0 - 0x270];
    s32 area2D0;
    u8 pad2D4[0x790 - 0x2D4];
    u32 flags790;
    u8 pad794[0x830 - 0x794];
    u8 state830;
    u8 pad831[0xA14 - 0x831];
    u32 flagsA14;
    u8 padA18[0xFAC - 0xA18];
    s16 valueFAC;
    u8 padFAE[0x1060 - 0xFAE];
    GameEntity *link1060;
} Object;

void fn_80074538(Object *e);
void fn_8007467C(Object *e);
void fn_800747C4(Object *e);
void fn_80074948(Object *e);
void fn_800D75D4(s32);
void fn_800FE8C0(Object *e, s32, s32);
s32 fn_80129D10(s32, s32);
void fn_8018B180(s32 mask, s32 set);
void fn_8019C7CC(void *);

/* Runs the step for state92. State 0 goes to 1 or 2 by comparing z with the player's value264; states 5 and 6 go to 3
   and 4 once z is more than 200 below or above the player's. State 7 waits for bit 0x4000 of flags790 or bit 0x40000000
   of flagsA14, then clears the former; unless area2D0 is 0xFF it first passes it to fn_8018B180, which sets bits of
   bitsAF0, and copies bitsAF0 to bits148 if the flagsA14 bit was clear. */
void fn_80074284(Object *e)
{
    GameEntity *player = &lbl_802C6280;
    s16 i;

    e->state830 = 0;
    switch (e->state92) {
    case 0:
        e->flagsA14 |= 0x20000000;
        if (GAME->modeC8C == 0) {
            fn_80129D10(1, 3);
        }
        if (GAME->modeC8C == 1) {
            fn_80129D10(1, 0xB);
        }
        if (e->z > player->value264) {
            e->state92 = 1;
        } else {
            e->state92 = 2;
        }
        e->countA2 = 1;
        if (e->state95 == 4) {
            fn_800D75D4(0xB);
        }
        e->speed26C = 8.0f;
        break;
    case 1:
        fn_80074538(e);
        break;
    case 2:
        fn_8007467C(e);
        break;
    case 3:
        if (e->state95 != 1) {
            fn_800747C4(e);
        }
        break;
    case 4:
        if (e->state95 != 1) {
            fn_80074948(e);
        }
        break;
    case 5:
        if (e->z - player->transform.position.z < -200.0f) {
            e->state92 = 3;
        }
        break;
    case 6:
        if (e->z - player->transform.position.z > 200.0f) {
            e->state92 = 4;
        }
        break;
    case 7:
        if (e->state95 == 2 || e->state95 == 6) {
            fn_800FE8C0(e, 1, 0);
        } else if (e->link1060 != NULL) {
            if (++e->timer9C > 60) {
                fn_8019C7CC(e->link1060);
                e->link1060 = NULL;
            }
        }
        e->countA2 = 2;
        if ((e->flags790 & 0x4000) || (e->flagsA14 & 0x40000000)) {
            if (e->area2D0 != 0xFF) {
                fn_8018B180(e->area2D0, 1);
                if (!(e->flagsA14 & 0x40000000)) {
                    for (i = 0; i <= 0; i++) {
                        GAME->bits148[i] = GAME->bitsAF0[i];
                    }
                }
            }
            e->flags790 &= ~0x4000;
        }
        break;
    case 8: /* empty in the original too: its compare tree is balanced for nine cases */
        break;
    }
    e->valueFAC = 10000;
}
