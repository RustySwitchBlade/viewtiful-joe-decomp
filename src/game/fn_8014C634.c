#include "game.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 pad91[0xA4 - 0x91];
    f32 valueA4;
    f32 valueA8;
    f32 valueAC;
    u8 padB0[0xD8 - 0xB0];
    GameEntity *entityD8;
    GameEntity *entityDC;
    GameEntity *entityE0;
    GameEntity *entityE4;
} Ctl;

GameEntity *fn_8009F8A4(s32, s32);
GameEntity *fn_8009F3C4(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
GameEntity *fn_800F47C8(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, int f, u8 group);
void fn_8014CF18(GameVec3 *position, int kind, f32 rotationY, f32 value, f32 offset);
void fn_8019CF9C(void *);

/* State 0 waits for flag 0x200000 of flagsAB0 and creates four pairs of entities. State 1 sets flag 4 of flags8C on
   the kept entity of each pair whose flag is set in flagsA90, and calls fn_8014CF18 for each of three further
   flags of flagsAB0 when fn_8009F8A4 finds no entity. */
void fn_8014C634(Ctl *e) {
    GameEntity *entity;
    GameVec3 position;

    if (lbl_803381B0->flagsAF0 & 0x800000) {
        fn_8019CF9C(e);
        return;
    }
    switch (e->state90) {
    case 0:
        if (lbl_803381B0->flagsAB0 & 0x200000) {
            entity = fn_8009F3C4(-1, 0x50160007, 0x9A, 1, 8, 0.0f, 4.0f, 5173.0f, 2829.0f, 0x1000202, 0xFF, 0);
            if (entity != NULL) {
                entity->countA2 = 10;
            }
            e->entityE0 = fn_800F47C8(-1, 0x40040003, 0xC4, 0, 8, 0.0f, 4.0f, 5173.0f, 2829.0f, 0x1000202, 0);
            entity = fn_8009F3C4(-1, 0x50160007, 0x9B, 0, 8, 0.0f, 0.0f, 4600.0f, 2425.0f, 0x1000202, 0xFF, 0);
            if (entity != NULL) {
                entity->countA2 = 8;
            }
            e->entityD8 = fn_800F47C8(-1, 0x40040003, 0xC3, 0, 8, 0.0f, 0.0f, 4600.0f, 2425.0f, 0x1000202, 0);
            entity = fn_8009F3C4(-1, 0x50160007, 0x9B, 0, 8, 0.0f, 0.0f, 4600.0f, 3475.0f, 0x1000202, 0xFF, 0);
            if (entity != NULL) {
                entity->countA2 = 9;
            }
            e->entityDC = fn_800F47C8(-1, 0x40040003, 0xC3, 0, 8, 0.0f, 0.0f, 4600.0f, 3475.0f, 0x1000202, 0);
            entity = fn_8009F3C4(-1, 0x50160007, 0x9B, 0, 8, 0.0f, 0.0f, 5200.0f, 4075.0f, 0x1000202, 0xFF, 0);
            if (entity != NULL) {
                entity->countA2 = 11;
            }
            e->entityE4 = fn_800F47C8(-1, 0x40040003, 0xC3, 0, 8, 0.0f, 0.0f, 5200.0f, 4075.0f, 0x1000202, 0);
            e->valueA4 = 0.0f;
            e->valueA8 = 0.0f;
            e->valueAC = 0.0f;
            e->state90++;
        }
        break;
    case 1:
        if (lbl_803381B0->flagsA90 & 0x800000) {
            e->entityD8->flags8C |= 4;
        }
        if (lbl_803381B0->flagsA90 & 0x400000) {
            e->entityDC->flags8C |= 4;
        }
        if (lbl_803381B0->flagsA90 & 0x200000) {
            e->entityE0->flags8C |= 4;
        }
        if (lbl_803381B0->flagsA90 & 0x100000) {
            e->entityE4->flags8C |= 4;
        }
        if ((lbl_803381B0->flagsAB0 & 0x1000000) && !(lbl_803381B0->flagsA90 & 0x800000)
            && fn_8009F8A4(0x7E, 0) == NULL) {
            e->valueA4 = 0.0f;
            position.x = 0.0f;
            position.y = 5810.0f;
            position.z = 2216.0f;
            fn_8014CF18(&position, 0, 0.0f, 0.0f, 0.0f);
        }
        if ((lbl_803381B0->flagsAB0 & 0x800000) && fn_8009F8A4(0x7E, 0) == NULL) {
            e->valueA8 = 0.0f;
            position.x = 330.0f;
            position.y = 4700.0f;
            position.z = 3070.0f;
            fn_8014CF18(&position, 0, 3.1415927f, 20.0f, 7.0f);
        }
        if ((lbl_803381B0->flagsAB0 & 0x400000) && fn_8009F8A4(0x7E, 2) == NULL) {
            e->valueAC = 0.0f;
            position.x = 730.0f;
            position.y = 5300.0f;
            position.z = 3670.0f;
            fn_8014CF18(&position, 2, 0.0f, 20.0f, -15.0f);
        }
        break;
    }
}
