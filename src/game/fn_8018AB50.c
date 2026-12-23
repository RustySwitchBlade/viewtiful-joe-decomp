#include "game.h"

typedef struct Pose {
    GameVec3 position;
    GameVec3 rotation;
} Pose;

#define POSE(entity, offset) ((Pose *)((u8 *)(entity) + (offset)))

void fn_8018AA64(GameEntity *entity);
void fn_80006A60(s32 group, GameVec3 *a, GameVec3 *b, GameVec3 *c, f32 z);

void fn_8018AB50(GameEntity *entity, f32 y, f32 z, f32 angle)
{
    GameVec3 a;
    u8 padA[4];
    GameVec3 b;
    u8 padB[4];
    GameVec3 c;

    if ((lbl_803381B0->flagsA70 & 0x8000) && entity->state97 == 1) {
        return;
    }
    fn_8018AA64(entity);
    POSE(entity, 0x60)->position.y = y;
    POSE(entity, 0x1F0)->position.y = y;
    POSE(entity, 0x184)->position.y = y;
    POSE(entity, 0x19C)->position.y = y;
    POSE(entity, 0x60)->position.z = z;
    POSE(entity, 0x1F0)->position.z = z;
    POSE(entity, 0x184)->position.z = z;
    POSE(entity, 0x19C)->position.z = z;
    POSE(entity, 0x60)->rotation.y = angle;
    POSE(entity, 0x1F0)->rotation.y = angle;
    POSE(entity, 0x184)->rotation.y = angle;
    POSE(entity, 0x60)->position.x = 0.0f;
    POSE(entity, 0x1F0)->position.x = 0.0f;
    POSE(entity, 0x184)->position.x = 0.0f;
    POSE(entity, 0x19C)->position.x = 0.0f;
    POSE(entity, 0x60)->rotation.x = 0.0f;
    POSE(entity, 0x1F0)->rotation.x = 0.0f;
    POSE(entity, 0x184)->rotation.x = 0.0f;
    POSE(entity, 0x19C)->rotation.x = 0.0f;
    POSE(entity, 0x60)->rotation.z = 0.0f;
    POSE(entity, 0x1F0)->rotation.z = 0.0f;
    POSE(entity, 0x184)->rotation.z = 0.0f;
    entity->referenceY = y;
    POSE(entity, 0x19C)->rotation.y = angle;
    POSE(entity, 0x19C)->rotation.z = 0.0f;
    fn_80006A60((s8)entity->group794, &a, &b, &c, z);
    *(f32 *)((u8 *)entity + 0x214) = b.y;
}
