#include "game.h"
#include "game_math.h"

void fn_80006A60(s8 group, f32 distance, GameVec3 *outPosition, GameVec3 *outRotation, GameVec3 *outOffset);
f32 fn_800EA2D4(f32 value);
void PSMTXRotRad(GameMatrix m, char axis, f32 rad);
void PSMTXMultVec(GameMatrix m, const GameVec3 *src, GameVec3 *dst);
void PSVECAdd(const GameVec3 *a, const GameVec3 *b, GameVec3 *ab);

/*
 * Moves a position and a rotation by an offset; a NULL input counts as zero. With flag 0x80000 the position's z is a
 * distance along the path of fn_80006A60: the position's x and y are added to the offset, the sum is turned by the
 * path's angle there and added to the path point (y replaces the point's y), and the angle is added to the rotation's y.
 * Without the flag the offset is only added to the position. outOffset gets fn_80006A60's third result, or the input
 * position without the flag. Outputs that are NULL are skipped.
 */
void fn_800067D0(s8 group, u32 flags, const GameVec3 *position, const GameVec3 *rotation, const GameVec3 *offset,
                 GameVec3 *outPosition, GameVec3 *outRotation, GameVec3 *outOffset)
{
    GameVec3 basePosition;
    GameVec3 baseRotation;
    GameVec3 baseOffset;
    GameVec3 newPosition;
    GameVec3 newRotation;
    GameVec3 newOffset;

    if (position == NULL) {
        memset(&basePosition, 0, sizeof(GameVec3));
    } else {
        basePosition = *position;
    }
    if (rotation == NULL) {
        memset(&baseRotation, 0, sizeof(GameVec3));
    } else {
        baseRotation = *rotation;
    }
    if (offset == NULL) {
        memset(&baseOffset, 0, sizeof(GameVec3));
    } else {
        baseOffset = *offset;
    }

    if (flags & 0x80000) {
        GameMatrix m;

        fn_80006A60(group, basePosition.z, &newPosition, &newRotation, &newOffset);
        baseOffset.x += basePosition.x;
        baseOffset.y += basePosition.y;
        PSMTXRotRad(m, 'y', newRotation.y);
        PSMTXMultVec(m, &baseOffset, &baseOffset);
        newPosition.x = baseOffset.x + newPosition.x;
        newPosition.y = baseOffset.y;
        newPosition.z = baseOffset.z + newPosition.z;
        newRotation.x = baseRotation.x;
        newRotation.y = fn_800EA2D4(baseRotation.y + newRotation.y);
        newRotation.z = baseRotation.z;
    } else {
        PSVECAdd(&basePosition, &baseOffset, &newPosition);
        newRotation = baseRotation;
        newOffset = basePosition;
    }

    if (outPosition != NULL) {
        *outPosition = newPosition;
    }
    if (outRotation != NULL) {
        *outRotation = newRotation;
    }
    if (outOffset != NULL) {
        *outOffset = newOffset;
    }
}
