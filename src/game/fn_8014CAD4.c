#include "game.h"

/* An 0x1270-byte entry of the work area's entity list; only the fields used here are named. */
typedef struct ListEntity {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 kind90;
    u8 pad91[0x94 - 0x91];
    u8 state94;
    u8 pad95[0xB0 - 0x95];
    f32 timerB0;
    u8 padB4[0x19C - 0xB4];
    GameVec3 vector19C;
    u8 pad1A8[0x1270 - 0x1A8];
} ListEntity;

/* Game work-area fields used here that game.h does not name. */
typedef struct GameView8014CAD4 {
    u8 pad0[4];
    ListEntity *entities4;
    u8 pad8[0x38 - 8];
    u32 entityCount38;
} GameView8014CAD4;

#define GAME_VIEW ((GameView8014CAD4 *)lbl_803381B0)

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 pad91[0xA4 - 0x91];
    f32 timerA4;
} Ctl;

void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(s32, s32, s32);
s32 fn_80005378(s32, s32, f32);
GameEntity *fn_8009F3C4(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
void fn_8009FEC0(s32, s32, s32);
void fn_800A0094(s32, s32);
s32 fn_80189E50(s32, void *);
void fn_8018A344(s32, s32);
void fn_8018A744(void *, s32);
void fn_8019CF9C(void *);

/* State 0 sets four work-area values from flags of flagsA70 and flagsAB0, clears timerB0 of the first matching entity
   for which fn_80189E50 returns nonzero, and on flag 0x200000 of flagsA90 makes a run of calls and starts the timer.
   State 1 creates three entities once the timer reaches 90. */
void fn_8014CAD4(Ctl *e) {
    ListEntity *entity;
    s16 i;

    if (lbl_803381B0->flagsAF0 & 0x800000) {
        fn_8019CF9C(e);
        return;
    }
    switch (e->state90) {
    case 0:
        if (!(lbl_803381B0->flagsA70 & 0x8000000)) {
            if (lbl_803381B0->flagsAB0 & 0x800000) {
                lbl_803381B0->value1BA8 = 80.0f;
                lbl_803381B0->value1BB4 = 80.0f;
                lbl_803381B0->value1BBC = 0.14f;
                lbl_803381B0->value1BC8 = 130.0f;
            } else {
                lbl_803381B0->value1BA8 = 0.0f;
                lbl_803381B0->value1BB4 = 0.0f;
                lbl_803381B0->value1BBC = 0.0f;
                lbl_803381B0->value1BC8 = 0.0f;
            }
        }
        for (i = 0; i < GAME_VIEW->entityCount38; i++) {
            entity = &GAME_VIEW->entities4[i];
            if ((entity->flags8C & 1) && entity->state94 == 0x7E && entity->kind90 == 2
                && fn_80189E50(0x17, &entity->vector19C)) {
                entity->timerB0 = 0.0f;
                break;
            }
        }
        if (lbl_803381B0->flagsA90 & 0x200000) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x99, 4, 6);
            fn_8009FEC0(0xC3, 4, 6);
            fn_8009FEC0(0xC4, 4, 6);
            fn_8009FEC0(0x9A, 3, 6);
            fn_8009FEC0(0x9B, 3, 6);
            fn_800A0094(0x2ED, 6);
            fn_800A0094(0x2EE, 6);
            fn_800A0094(0x2EF, 6);
            fn_800A0094(0x2F0, 6);
            fn_80005378(2, 0x14, 20.0f);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(1244.0f, 5170.0f, 778.0f, 0.81f, 5.24f, 740.0f);
            e->timerA4 = 0.0f;
            e->state90++;
        }
        break;
    case 1:
        e->timerA4 += 1.0f;
        if (e->timerA4 >= 90.0f) {
            fn_8018A744(e, 0);
            e->state90++;
            fn_8009F3C4(-1, 0x10140007, 0x86, 0, 8, 0.0f, 0.0f, 5850.0f, 3150.0f, 0x1000202, 0xFF, 0);
            fn_8009F3C4(-1, 0x10140007, 0x86, 1, 8, 0.0f, 0.0f, 5850.0f, 3450.0f, 0x1000202, 0xFF, 0);
            fn_8009F3C4(-1, 0x10140007, 0x86, 0, 8, 0.0f, 0.0f, 5850.0f, 3750.0f, 0x1000202, 0xFF, 0);
        }
        break;
    }
}
