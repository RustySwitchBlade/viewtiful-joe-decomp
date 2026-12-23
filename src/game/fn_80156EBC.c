#include "game.h"

/* Words of the main work area that this function uses; game.h names only some of them. */
typedef struct {
    u8 pad0[0x148];
    u32 flags148[1];
    u8 pad14C[0xAF0 - 0x14C];
    u32 flagsAF0[1];
    u8 padAF4[0x1BA4 - 0xAF4];
    f32 value1BA4;
    f32 value1BA8;
    f32 value1BAC;
    f32 value1BB0;
    f32 value1BB4;
    f32 value1BB8;
    f32 value1BBC;
    f32 value1BC0;
    f32 value1BC4;
} GameWork;

#define WORK ((GameWork *)lbl_803381B0)

void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_8018B180(s32, s32);
void fn_80003568(void);

/* Sets the values at 0x1BA4..0x1BC4 of the work area from bit 0x01000000 of flagsAA4, then steps through state91.
 * State 1 lasts until index9C passes 336. When bit 0x00400000 of flagsAB0 is set, the word at 0xAF0 is copied to 0x148. */
void fn_80156EBC(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    s16 i;

    lbl_803381B0->flagsA78 |= 0x40000000;
    if (lbl_803381B0->flagsAA4 & 0x01000000) {
        WORK->value1BA4 = 0.0f;
        WORK->value1BA8 = 0.0f;
        WORK->value1BAC = 0.0f;
        WORK->value1BB0 = 0.0f;
        WORK->value1BB4 = 0.0f;
        WORK->value1BB8 = 0.0f;
        WORK->value1BBC = 0.0f;
        WORK->value1BC0 = 0.0f;
        WORK->value1BC4 = 0.0f;
    } else {
        WORK->value1BA8 = -200.0f;
        WORK->value1BB4 = -200.0f;
        WORK->value1BBC = -0.4f;
        WORK->value1BC0 = 0.0f;
        WORK->value1BC4 = 0.0f;
    }
    switch (entity->state91) {
    case 0:
        entity->index9C = 0;
        fn_800F93A4(player, 5, 20, 0, 0);
        entity->state91++;
        break;
    case 1:
        entity->index9C++;
        if (entity->index9C > 336) {
            lbl_803381B0->flagsA90 &= ~0x40;
            entity->state91++;
        }
        /* fall through */
    case 2:
        if (!(lbl_803381B0->flagsAB0 & 0x00400000)) {
            break;
        }
        lbl_803381B0->flagsA78 &= ~0x40000000;
        fn_8018B180(0x8000, 1);
        for (i = 0; i < 1; i++) {
            WORK->flags148[i] = WORK->flagsAF0[i];
        }
        fn_80003568();
        /* fall through */
    case 3:
        entity->kind90 = 2;
        break;
    }
}
