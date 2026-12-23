#include "game.h"
#include "game_entity.h"
#include "game_math.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef f32 Mtx34[3][4];

void fn_801A80F8(GameEntity *, s32, s32, s32, s32, s32);
void fn_801A4C60(void *, GameVec3 *);
void PSMTXMultVec(void *, GameVec3 *, GameVec3 *);
f32 fn_800DF310(void *, GameVec3 *, GameVec3 *, GameVec3 *);

void fn_800EF2FC(GameEntity *e)
{
    GameVec3 corners[4];

    AT(u32, e, 0x178) |= 0x40;
    fn_801A80F8(e, 0x20, 3, 3, 2, 2);
    if (e->flags8C & 0x40000) {
        fn_801A4C60(AT(void *, e, 0xC8), &corners[0]);
        PSMTXMultVec(AT(void *, e, 0x84), &corners[0], &corners[0]);
        PSMTXMultVec(AT(void *, e, 0x84), &corners[1], &corners[1]);
        PSMTXMultVec(AT(void *, e, 0x84), &corners[2], &corners[2]);
        if (fn_800DF310((u8 *)lbl_803381B0 + 0x19E8, &corners[0], &corners[1], &corners[2]) <= 1.1920929e-07f) {
            AT(u32, lbl_803381B0, 0xA98) |= 0x10000;
        } else {
            AT(u32, lbl_803381B0, 0xA98) &= ~0x10000;
        }
        if ((AT(u32, lbl_803381B0, 0xA9C) ^ AT(u32, lbl_803381B0, 0xAA0)) & 0x10000) {
            AT(u32, lbl_803381B0, 0xA98) |= 0x2000;
        }
        if (AT(s32, lbl_803381B0, 0xA8C) < 0) {
            AT(u8, e, 0x90) = 3;
        }
    }
}
