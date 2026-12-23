#include "game.h"

typedef struct Object {
    u8 pad0[0x324];
    GameVec3 vector324;
    GameVec3 vector330;
    f32 length33C;
    f32 xzLength340;
} Object;

f32 fn_800E906C(const GameVec3 *vector);
f32 sqrtf(f32);

/* Stores the two vectors in the object, with the length of the second and that of its x and z. */
void fn_801A8ABC(Object *object, GameVec3 *vector324, GameVec3 *vector330)
{
    object->vector324.x = vector324->x;
    object->vector324.y = vector324->y;
    object->vector324.z = vector324->z;
    object->vector330.x = vector330->x;
    object->vector330.y = vector330->y;
    object->vector330.z = vector330->z;
    object->length33C = fn_800E906C(&object->vector330);
    object->xzLength340 =
        sqrtf(object->vector330.x * object->vector330.x + object->vector330.z * object->vector330.z);
}
