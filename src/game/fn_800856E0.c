#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern u8 lbl_8021B670[];
void fn_800A3E34(GameEntity *entity, s32, s32, s32, s32, s32);
void fn_800DDA94(GameEntity *entity, void *table, s32);
GameEntity *fn_800F47C8(s32 a, s32 b, s32 c, s32 d, s32 e, f32 x, f32 y, f32 z, f32 w, s32 f, u8 group);
void fn_800EA618(void *link, GameEntity *entity, s32 mode);
void fn_801A8ABC(GameEntity *entity, GameVec3 *vector324, GameVec3 *vector330);
void fn_800FE8D8(GameEntity *entity, s32 a, s32 b, s32 c, s32 d);

void fn_800856E0(GameEntity *entity)
{
    u16 motions[4] = { 8, 6, 4, 2 };
    GameVec3 vector324;
    GameVec3 vector330;
    GameEntity *child;

    fn_800A3E34(entity, 30000, 1, 0, 0, 0);
    entity->flags8C |= 0x18000;
    fn_800DDA94(entity, lbl_8021B670, 1);
    child = fn_800F47C8(-1, 7, 0xD2, 0, AT(s32, entity, 0x2D0), 0.0f, 0.0f, 0.0f, 0.0f, AT(s32, entity, 0x790), 0);
    AT(GameEntity *, entity, 0x1060) = child;
    if (child != NULL) {
        fn_800EA618((u8 *)child + 0x250, entity, 0);
        if ((AT(u32, lbl_803381B0, 0xC8C) & 0xFFFF0000) == 0x03030000) {
            child->transform.rotation.z = 3.1415927f;
            AT(f32, child, 0x1B0) = 3.1415927f;
            AT(f32, child, 0x198) = 3.1415927f;
        }
    }
    vector324.x = 0.0f;
    vector324.y = 0.0f;
    vector324.z = 0.0f;
    vector330.x = 300.0f;
    vector330.y = 300.0f;
    vector330.z = 800.0f;
    fn_801A8ABC(entity, &vector324, &vector330);
    AT(s16, entity, 0x79A) = -1;
    fn_800FE8D8(entity, entity->kind90, motions[entity->state95], 0, 0);
    entity->kind90++;
}
