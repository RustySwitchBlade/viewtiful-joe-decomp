#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_801208B0(s32 handle);
s32 fn_80129D10(s32, s32);
void fn_8018E1F4(GameEntity *entity, s32);
void fn_8018EDEC(s32, s32, GameVec3 *);

void fn_8018ECA4(GameEntity *entity)
{
    GameVec3 pos;
    f32 dt;
    s32 inPlace;

    dt = lbl_803381B0->value52478;
    pos.y = AT(f32, lbl_803381B0, 0x52424);
    pos.x = AT(f32, entity, 0x19C);
    pos.z = AT(f32, entity, 0x1A4);
    inPlace = entity->state97 == 1 && (*(u32 *)&entity->kind90 & 0xFFFF0000) == 0x01060000;
    if (AT(f32, entity, 0x1A0) > pos.y || inPlace == 1) {
        AT(f32, entity, 0x984) = 0.0f;
        AT(f32, entity, 0x988) = 0.0f;
        if (AT(s32, entity, 0xB70) != 0) {
            fn_801208B0(AT(s32, entity, 0xB70));
            AT(s32, entity, 0xB70) = 0;
        }
    } else {
        if (AT(s32, entity, 0xB70) == 0) {
            AT(s32, entity, 0xB70) = fn_80129D10(1, 0x18);
        }
        AT(f32, entity, 0x988) += dt;
        if (AT(f32, entity, 0x988) >= 120.0f) {
            AT(f32, entity, 0x988) = 120.0f;
            fn_8018E1F4(entity, 3);
        }
        AT(f32, entity, 0x984) -= dt;
        if (AT(f32, entity, 0x984) <= 0.0f) {
            AT(f32, entity, 0x984) = 2.0f;
            fn_8018EDEC(0x8239, 0x823A, &pos);
        }
    }
}
