#include "game.h"

/* The placement record an object is set up from. */
typedef struct Placement {
    u8 pad0[4];
    u32 flags;
    u8 pad8[3];
    u8 stateB;
    u8 padC[3];
    u8 stateF;
    f32 angle;
    u32 value14;
    GameVec3 position;
    u32 value24;
    u8 pad28;
    u8 group;
} Placement;

typedef struct ModelEntry {
    u16 id;
    u8 pad2;
    u8 value3;
    void *archive;
    void *textures;
    void *file;
    void *faces;
} ModelEntry;

/* The object fields this function touches, by offset. */
typedef struct Object {
    f32 matrix[3][4];
    u8 pad30[0x60 - 0x30];
    GameVec3 position60;
    GameVec3 rotation6C;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[4];
    u8 state94;
    u8 state95;
    u8 pad96[0x160 - 0x96];
    void *archive;
    void *textures;
    void *file168;
    void *faceSet;
    u8 pad170[0x184 - 0x170];
    GameVec3 position184;
    GameVec3 rotation190;
    GameVec3 position19C;
    GameVec3 rotation1A8;
    GameVec3 position1B4;
    GameVec3 position1C0;
    GameVec3 rotation1CC;
    GameVec3 rotation1D8;
    GameVec3 rotation1E4;
    GameVec3 position1F0;
    GameVec3 rotation1FC;
    GameVec3 rotation208;
    u8 pad214[0x25C - 0x214];
    GameVec3 position25C;
    u8 pad268[0x2C4 - 0x268];
    u32 flags2C4;
    u8 pad2C8[0x2D0 - 0x2C8];
    u32 value2D0;
    f32 value2D4;
    u8 pad2D8[0x2E0 - 0x2D8];
    f32 value2E0;
    u8 pad2E4[0x304 - 0x2E4];
    void *faceObject;
    u8 pad308[0x78C - 0x308];
    u8 *extraBuffer;
    u32 value790;
    u8 group794;
    u8 value795;
} Object;

void PSMTXIdentity(f32 (*)[4]);
void *fn_800DF83C(void *faces, Object *object, s32 mode);
s32 fn_801A51B4(Object *object, u8 *buffer, s32 initTextures);

/* Sets up an object from its placement and its model entry and builds its meshes in `buffer`, with
   `extraSize` bytes reserved behind them. Returns the number of bytes used, or 0x80000000 when the
   meshes can't be built. */
s32 fn_801A4FD4(Object *object, Placement *placement, s32 extraSize, ModelEntry *entry, u8 *buffer)
{
    s32 used = 0;

    object->flags8C = placement->flags;
    object->state94 = placement->stateB;
    object->state95 = placement->stateF;
    object->value2D0 = placement->value14;
    object->value790 = placement->value24;
    object->group794 = placement->group;
    object->position60.x = object->position184.x = object->position1F0.x = object->position19C.x = placement->position.x;
    object->position60.y = object->position184.y = object->position1F0.y = object->position19C.y = placement->position.y;
    object->position60.z = object->position184.z = object->position1F0.z = object->position19C.z = placement->position.z;
    object->position25C.x = object->position1B4.x = object->position1C0.x = placement->position.x;
    object->position25C.y = object->position1B4.y = object->position1C0.y = placement->position.y;
    object->position25C.z = object->position1B4.z = object->position1C0.z = placement->position.z;
    object->rotation6C.y = object->rotation190.y = object->rotation1FC.y = object->rotation1A8.y = placement->angle;
    object->rotation1CC.y = object->rotation1D8.y = object->rotation1E4.y = placement->angle;
    object->rotation208.y = object->rotation190.y;
    object->value2D4 = object->position184.y;
    object->archive = entry->archive;
    object->textures = entry->textures;
    object->file168 = entry->file;
    object->faceSet = entry->faces;
    object->value795 = entry->value3;
    object->value2E0 = 10000.0f;
    if (object->flags8C & 0x40000000) {
        object->flags2C4 |= 0x20000;
    }
    if (object->flags8C & 0x80000000) {
        object->flags2C4 |= 0x40000;
    }
    PSMTXIdentity(object->matrix);
    if (object->faceSet != NULL) {
        object->faceObject = fn_800DF83C(object->faceSet, object, -1);
    }
    if (object->archive != NULL) {
        s32 size = fn_801A51B4(object, buffer, 1) + 31;

        used = size & ~31;
        if (size < 0) {
            return 0x80000000;
        }
        if (extraSize != 0) {
            object->extraBuffer = buffer + used;
            used += extraSize;
        }
    } else {
        object->flags8C &= ~4;
    }
    return (used + 31) & ~31;
}
