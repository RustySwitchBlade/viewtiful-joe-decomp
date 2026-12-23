#include "game.h"
#include "game_entity.h"

/* Partial view of a GameEntity: position, rotation, and the copies of the two kept here. */
typedef struct {
    u8 pad0[0x60];
    GameVec3 position;
    GameVec3 rotation;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[0x184 - 0x90];
    GameVec3 position184;
    GameVec3 rotation190;
    GameVec3 position19C;
    GameVec3 rotation1A8;
    GameVec3 position1B4;
    GameVec3 position1C0;
    GameVec3 previousRotation;
    GameVec3 rotation1D8;
    GameVec3 rotation1E4;
    GameVec3 position1F0;
    GameVec3 rotation1FC;
    GameVec3 rotation208;
    f32 value214;
    f32 value218;
    u32 flags21C;
    u8 pad220[0x25C - 0x220];
    GameVec3 previousPosition;
    u8 pad268[0x794 - 0x268];
    s8 group794;
} EntityView;

/* The part of the game state read here. */
typedef struct {
    u8 pad0[0xA74];
    u32 flagsA74;
} GameView;

void fn_80006A60(s8 group, f32 z, GameVec3 *a, GameVec3 *b, GameVec3 *c);
void fn_800067D0(s8 group, u32 flag, const GameVec3 *position, const GameVec3 *rotation, const GameVec3 *a,
                 GameVec3 *outPosition, GameVec3 *outRotation, s32 b);
f32 fn_800E9CF8(f32 a, f32 b);
f32 fn_800EA2D4(f32 value);

/*
 * Keeps an entity's position and rotation, and their previous values, in step with fn_800067D0. With flag 0x40000:
 * step 0 puts the untransformed pair (0x184) back; step 1 saves it again and transforms the current and the previous
 * pair; step 2 makes the previous pair equal to the untransformed one. Without the flag, steps 0 and 2 copy the
 * current pair to the previous one. fn_80006260 does the same for world objects.
 */
void fn_80005E84(EntityView *entity, int step)
{
    switch (step) {
    case 0:
        if (entity->flags8C & 0x40000) {
            entity->position = entity->position184;
            entity->rotation = entity->rotation190;
            if (((GameView *)lbl_803381B0)->flagsA74 & 0x10000000) {
                entity->previousPosition = entity->position1F0;
                entity->previousRotation = entity->rotation1FC;
            } else {
                entity->previousPosition = entity->position184;
                entity->previousRotation = entity->rotation190;
            }
        } else {
            entity->previousPosition = entity->position;
            entity->previousRotation = entity->rotation;
        }
        entity->flags8C |= 0x80000;
        break;
    case 1:
        if (entity->flags8C & 0x40000) {
            GameVec3 out0;
            GameVec3 out1;
            GameVec3 out2;

            entity->position184 = entity->position1F0 = entity->position;
            entity->rotation190 = entity->rotation1FC = entity->rotation;
            entity->position1B4 = entity->previousPosition;
            entity->rotation1D8 = entity->previousRotation;
            fn_80006A60(entity->group794, entity->position184.z, &out0, &out1, &out2);
            entity->value214 = out1.y;
            fn_800067D0(entity->group794, 0x80000, &entity->position184, &entity->rotation190, NULL,
                        &entity->position, &entity->rotation208, 0);
            fn_800067D0(entity->group794, 0x80000, &entity->position1B4, &entity->rotation1D8, NULL,
                        &entity->previousPosition, &entity->previousRotation, 0);
            entity->rotation.x = entity->rotation208.x;
            entity->rotation.z = entity->rotation208.z;
            if (!(entity->flags8C & 0x800000)) {
                entity->rotation.y = entity->rotation1A8.y +
                                     fn_800EA2D4(fn_800E9CF8(entity->rotation208.y, entity->rotation1A8.y) *
                                                 entity->value218);
            } else {
                entity->rotation.y = entity->rotation208.y;
            }
        }
        entity->position19C = entity->position;
        entity->rotation1A8 = entity->rotation;
        entity->position1C0 = entity->previousPosition;
        entity->rotation1E4 = entity->previousRotation;
        entity->flags8C &= ~0x80000;
        entity->flags21C |= 1;
        break;
    case 2:
        if (entity->flags8C & 0x40000) {
            entity->previousPosition = entity->position184;
            entity->previousRotation = entity->rotation190;
        } else {
            entity->previousPosition = entity->position;
            entity->previousRotation = entity->rotation;
        }
        break;
    }
}
