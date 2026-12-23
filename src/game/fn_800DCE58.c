#include "game.h"

typedef struct Area Area;
typedef struct Face Face;
typedef struct FaceObject FaceObject;

/* The arguments fn_800DD5F8 makes an area from. */
typedef struct AreaInit {
    s32 index;
    GameVec3 center;
    GameVec3 rotation;
    GameVec3 extent;
    s32 value28;
    s8 shape;
    s8 kind;
    s8 mode;
    u8 value2F;
    u8 value30;
    u8 pad31[3];
    s32 value34;
} AreaInit;

void *memset();
Area *fn_800DD5F8(GameEntity *entity, u8 *areas, s32 count, AreaInit *init, s32 owner);
void fn_800DF928(void);
s32 fn_800DBE2C(s32 kind, GameVec3 *from, GameVec3 *to, Area *area, u32 mask, GameVec3 *hit, FaceObject **object,
                Face **face, u32 flags);

s32 fn_800DCE58(GameVec3 *from, GameVec3 *to, GameVec3 *out, s32 refresh)
{
    GameVec3 hit;
    u8 list[0x60];
    AreaInit init = {
        -1, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f}, {1.0f, 1.0f, 0.0f}, 0x0F, 1, 3, -1, 0, 10, {0, 0, 0}, 0
    };
    FaceObject *object;
    Face *face;
    Area *area;

    memset(list, 0, 0x60);
    area = fn_800DD5F8(NULL, list, 1, &init, 3);
    if (refresh == 0) {
        fn_800DF928();
    }
    if (fn_800DBE2C(3, from, to, area, 0xFF000000, &hit, &object, &face, 0x18) != 0) {
        *out = hit;
        return 1;
    }
    *out = *from;
    return 0;
}
