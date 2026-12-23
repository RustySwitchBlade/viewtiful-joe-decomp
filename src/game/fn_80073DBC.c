#include "game.h"

#define GAME ((GameView *)lbl_803381B0)

/* The game fields used here. */
typedef struct GameView {
    u8 pad0[0xA90];
    u32 flagsA90;
    u8 padA94[0xAF4 - 0xA94];
    s8 valueAF4;
    u8 padAF5[0xC8C - 0xAF5];
    u8 valueC8C;
    u8 valueC8D;
    u8 padC8E[0x52430 - 0xC8E];
    u16 value52430;
} GameView;

/* A record for fn_800DD9A0. */
typedef struct HitDef {
    s32 value0;
    GameVec3 offset4;
    u8 pad10[0x28 - 0x10];
    u32 flags28;
    u8 pad2C[0x38 - 0x2C];
} HitDef;

/* The object fn_80073DBC updates; only the fields used here. */
typedef struct Object {
    u8 pad0[0x90];
    u8 state90;
    u8 pad91[0x94 - 0x91];
    u8 state94;
    u8 state95;
    u8 pad96[0x98 - 0x96];
    u16 value98;
    u8 pad9A[0xA2 - 0x9A];
    s16 countA2;
    u8 padA4[0x15B - 0xA4];
    u8 mode15B;
    u8 pad15C[0x7A8 - 0x15C];
    s32 flags7A8;
    u8 pad7AC[0x1060 - 0x7AC];
    GameEntity *link1060;
} Object;

extern HitDef lbl_80219B80[7];
extern void (*lbl_80219D08[])(Object *); /* indexed by state90 */

void fn_80074114(Object *e, HitDef *hit);
void fn_800A28EC(Object *e, int a);
void fn_800DD4C4(Object *e);
void fn_800DD9A0(Object *e, HitDef *hit);
void fn_8019C5C0(void *);
void fn_8019C7CC(void *);

/* Runs the handler for state90 while mode15B is 0. Unless state95 is 3, and only while state90 is at most 1 and either
   valueAF4 is -1 or state95 is 4 or 6, passes copies of the records of lbl_80219B80 to fn_800DD9A0 for state94 0x32
   (one record at four heights, 60 apart) and 0x43 (three records). With the top bit of flags7A8 set, unlinks link1060
   and this object instead of calling fn_800DD4C4. */
void fn_80073DBC(Object *e)
{
    HitDef hit;
    s16 i;

    if (GAME->value52430 == 0) {
        e->mode15B = 0;
    }
    if (e->mode15B == 0) {
        lbl_80219D08[e->state90](e);
    } else if (e->mode15B == 2) {
        fn_800A28EC(e, 0);
    }
    if (e->state95 != 3) {
        if (e->state90 <= 1 && (GAME->valueAF4 == -1 || e->state95 == 4 || e->state95 == 6)) {
            if (e->state94 == 0x32) {
                hit = lbl_80219B80[5];
                for (i = 0; i < 4; i++) {
                    hit.offset4.y -= 60.0f;
                    fn_80074114(e, &hit);
                    fn_800DD9A0(e, &hit);
                }
            }
            if (e->state94 == 0x43) {
                if (GAME->valueC8C == 0 && GAME->valueC8D == 0 && e->value98 == 3
                    && !(GAME->flagsA90 & 0x400000)) {
                    return;
                }
                hit = lbl_80219B80[4];
                fn_80074114(e, &hit);
                fn_800DD9A0(e, &hit);
                hit = lbl_80219B80[5];
                fn_80074114(e, &hit);
                fn_800DD9A0(e, &hit);
                hit = lbl_80219B80[6];
                fn_80074114(e, &hit);
                fn_800DD9A0(e, &hit);
            }
        }
    } else {
        e->countA2 = 2;
    }
    if (e->flags7A8 < 0) {
        fn_8019C7CC(e->link1060);
        fn_8019C5C0(e);
    } else {
        fn_800DD4C4(e);
    }
}
