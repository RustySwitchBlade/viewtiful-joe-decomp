#include "game.h"
#include "game_entity.h"

/* Partial view of a GameWorldObject: position, rotation, and the copies of the two kept here. */
typedef struct {
    u8 pad0[0x40];
    GameVec3 position;
    GameVec3 previousPosition;
    u8 pad58[0x74 - 0x58];
    GameVec3 rotation;
    u8 pad80[0x248 - 0x80];
    u32 flags248;
    s8 group24C;
    u8 pad24D[0x264 - 0x24D];
    GameVec3 position264;
    GameVec3 rotation270;
    GameVec3 position27C;
    GameVec3 rotation288;
    GameVec3 position294;
    GameVec3 position2A0;
    GameVec3 previousRotation;
    GameVec3 rotation2B8;
    GameVec3 rotation2C4;
    GameVec3 position2D0;
    GameVec3 rotation2DC;
    u8 pad2E8[0x2F4 - 0x2E8];
    f32 value2F4;
    u8 pad2F8[0x2FC - 0x2F8];
    u32 flags2FC;
} WorldObjectView;

void fn_80006A60(s8 group, f32 z, GameVec3 *a, GameVec3 *b, GameVec3 *c);
void fn_800067D0(s8 group, u32 flag, const GameVec3 *position, const GameVec3 *rotation, const GameVec3 *a,
                 GameVec3 *outPosition, GameVec3 *outRotation, s32 b);
f32 fn_800E9CF8(f32 a, f32 b);
f32 fn_800EA2D4(f32 value);

/*
 * Keeps a world object's position and rotation, and their previous values, in step with fn_800067D0. With flag
 * 0x40000: step 0 puts the untransformed pair (0x264) back; step 1 saves it again and transforms the current and the
 * previous pair, or reuses the kept results if nothing changed; step 2 makes the previous pair equal to the
 * untransformed one. Without the flag, steps 0 and 2 copy the current pair to the previous one.
 */
void fn_80006260(WorldObjectView *object, int step)
{
    switch (step) {
    case 0:
        if (object->flags248 & 0x40000) {
            object->position27C = object->position;
            object->rotation288 = object->rotation;
            object->position = object->position264;
            object->rotation = object->rotation270;
            object->position294 = object->position264;
            object->rotation2B8 = object->rotation270;
            object->previousPosition = object->position264;
            object->previousRotation = object->rotation270;
            object->position2A0 = object->position27C;
            object->rotation2C4 = object->rotation288;
        } else {
            object->previousPosition = object->position;
            object->previousRotation = object->rotation;
        }
        object->flags248 |= 0x80000;
        break;
    case 1:
        if (object->flags248 & 0x40000) {
            if ((object->flags2FC & 1) && object->position.x == object->previousPosition.x &&
                object->position.y == object->previousPosition.y && object->position.z == object->previousPosition.z &&
                object->rotation.x == object->previousRotation.x && object->rotation.y == object->previousRotation.y &&
                object->rotation.z == object->previousRotation.z) {
                object->position = object->position27C;
                object->rotation = object->rotation288;
                object->previousPosition = object->position2A0;
                object->previousRotation = object->rotation2C4;
            } else {
                GameVec3 out0;
                GameVec3 out1;
                GameVec3 out2;

                object->position264 = object->position2D0 = object->position;
                object->rotation270 = object->rotation2DC = object->rotation;
                object->position294 = object->previousPosition;
                object->rotation2B8 = object->previousRotation;
                fn_80006A60(object->group24C, object->position264.z, &out0, &out1, &out2);
                object->value2F4 = out1.y;
                fn_800067D0(object->group24C, 0x80000, &object->position264, &object->rotation270, NULL,
                            &object->position, &object->rotation, 0);
                fn_800067D0(object->group24C, 0x80000, &object->position294, &object->rotation2B8, NULL,
                            &object->previousPosition, &object->previousRotation, 0);
            }
            object->rotation.y = object->previousRotation.y +
                                 fn_800EA2D4(fn_800E9CF8(object->rotation.y, object->previousRotation.y) * 0.05f);
        }
        object->position27C = object->position;
        object->rotation288 = object->rotation;
        object->flags248 &= ~0x80000;
        object->flags2FC |= 1;
        break;
    case 2:
        if (object->flags248 & 0x40000) {
            object->position294 = object->position264;
            object->rotation2B8 = object->rotation270;
            object->previousPosition = object->position264;
            object->previousRotation = object->rotation270;
            object->position2A0 = object->position27C;
            object->rotation2C4 = object->rotation288;
        } else {
            object->previousPosition = object->position;
            object->previousRotation = object->rotation;
        }
        break;
    }
}
