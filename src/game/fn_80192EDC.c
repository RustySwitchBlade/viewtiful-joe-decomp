#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct BitsWork {
    u8 pad0[0xA90];
    u32 bitsA90[2];
} BitsWork;

void fn_801208B0(s32 handle);
void fn_8018E1F4(GameEntity *entity, s32);
void fn_8018EDEC(s32, s32, GameVec3 *);

void fn_80192EDC(GameEntity *entity, s32 limit, u32 bit)
{
    f32 dt = lbl_803381B0->value52478;
    GameVec3 pos = *(GameVec3 *)((u8 *)entity + 0x19C);

    if (((BitsWork *)lbl_803381B0)->bitsA90[bit >> 5] & (0x80000000 >> (bit & 31))) {
        AT(f32, entity, 0x9A0) += dt;
        if (AT(f32, entity, 0x9A0) >= (f32)limit) {
            AT(f32, entity, 0x9A0) = 0.0f;
            fn_8018E1F4(entity, 3);
        }
        AT(f32, entity, 0x99C) -= dt;
        if (AT(f32, entity, 0x99C) <= 0.0f) {
            AT(f32, entity, 0x99C) = 2.0f;
            fn_8018EDEC(0x8239, 0x823A, &pos);
        }
        ((BitsWork *)lbl_803381B0)->bitsA90[bit >> 5] &= ~(0x80000000 >> (bit & 31));
    } else {
        AT(f32, entity, 0x99C) = 0.0f;
        AT(f32, entity, 0x9A0) = 0.0f;
        if (AT(s32, entity, 0xB70) != 0) {
            fn_801208B0(AT(s32, entity, 0xB70));
            AT(s32, entity, 0xB70) = 0;
        }
    }
}
