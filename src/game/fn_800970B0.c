#include "game.h"
#include "game_entity.h"

typedef struct {
    f32 m[3][4];
} Matrix970B0;

typedef struct {
    u8 pad0[0x19C];
    GameVec3 position19C;
    u8 pad1A8[0x254 - 0x1A8];
    Matrix970B0 *matrix254;
} Part970B0;

typedef struct {
    Matrix970B0 matrix;
    u8 pad30[0x1060 - 0x30];
    Part970B0 *parts[3];
} Owner970B0;

void PSMTXMultVec(Matrix970B0 *, GameVec3 *, GameVec3 *);
void PSVECAdd(GameVec3 *, GameVec3 *, GameVec3 *);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(GameWorldObject *, u32, int, int, int, f32, f32, f32, f32);

/* Creates object 0x128 beside each of the three parts, offset by the local point (-50, 0, 0) turned by the
   owner's matrix. */
void fn_800970B0(Owner970B0 *e) {
    s16 i;

    for (i = 0; i <= 2; i++) {
        GameVec3 offset;
        GameVec3 position;
        Matrix970B0 rotation;
        GameWorldObject *object;
        Part970B0 *part = e->parts[i];

        offset.x = -50.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
        rotation = e->matrix;
        rotation.m[0][3] = 0.0f;
        rotation.m[1][3] = 0.0f;
        rotation.m[2][3] = 0.0f;
        PSMTXMultVec(&rotation, &offset, &offset);
        PSMTXMultVec(part->matrix254, &part->position19C, &position);
        PSVECAdd(&position, &offset, &position);
        object = fn_800C513C(0x128, 0, &position);
        if (object != NULL) {
            fn_800C52FC(object, 0x8000, 0xF0, 0x10, 1, 0.96f, 1.0f, 0.06f, 0.0f);
        }
    }
}
