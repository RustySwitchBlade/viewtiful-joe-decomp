#include "game.h"

typedef GameVec3 Vec;
/* The fields of an object that this file touches. Its own matrix comes first. */
typedef struct Thing {
    f32 matrix[3][4];
    u8 pad30[0x60 - 0x30];
    Vec position;
    Vec rotation;
    Vec scale;
    u8 pad84[0x178 - 0x84];
    u32 flags178;
    u8 pad17C[0x254 - 0x17C];
    void *parentMatrix;
} Thing;
void fn_800F8A3C(Thing *, Vec *);
void fn_800F89C4(Thing *, Vec *);
void fn_800F8AB4(Thing *, Vec *);
void PSMTXConcat(void *, void *, void *);

/* Rebuilds the object's matrix from its rotation, position and scale, then puts it under
   its parent's. The rotation about y is first brought back into range. */
void fn_801A5810(Thing *thing)
{
    Vec copy;
    if (thing->flags178 & 4) return;
    while (thing->rotation.y >= 3.1415927410125732f) thing->rotation.y -= 6.2831854820251465f;
    while (thing->rotation.y <= -3.1415927410125732f) thing->rotation.y += 6.2831854820251465f;
    if (thing->flags178 & 0x08000000) {
        copy = thing->rotation;
        fn_800F8A3C(thing, &copy);
    } else {
        copy = thing->rotation;
        fn_800F89C4(thing, &copy);
    }
    thing->matrix[0][3] = thing->position.x;
    thing->matrix[1][3] = thing->position.y;
    thing->matrix[2][3] = thing->position.z;
    copy = thing->scale;
    fn_800F8AB4(thing, &copy);
    PSMTXConcat(thing->parentMatrix, thing, thing);
}
