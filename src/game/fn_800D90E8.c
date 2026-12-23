#include "game.h"

typedef struct Body {
    u8 pad0[0x60];
    GameVec3 position;
    GameVec3 rotation;
    u8 pad78[0x14];
    u32 flags8C;
    u8 pad90[0xE4];
    u32 flags174;
    u32 flags178;
    u8 pad17C[0x2C];
    GameVec3 restRotation;
    u8 pad1B4[0xC];
    GameVec3 restPosition;
    u8 pad1CC[0x3C];
    GameVec3 baseRotation;
    u8 pad214[0x3C];
    struct Body *parent;
    u8 pad254[8];
    GameVec3 basePosition;
    u8 pad268[0xC];
    u32 group;
} Body;

void fn_800DD4C4(Body *);
void fn_801A5A78(Body *);
void fn_8018EC18(Body *);

void fn_800D90E8(s32 mode)
{
    Body *list[256];
    s32 count;
    Body *body;
    Body *parent;
    s16 i;

    count = fn_800EA708((GameEntity **)list, 3, 0);
    for (i = 0; i < count; i++) {
        body = list[i];
        fn_800DD4C4(body);
        fn_801A5A78(body);
        fn_8018EC18(body);
        if (mode == 1) {
            body->restPosition = body->basePosition = body->position;
            body->restRotation = body->rotation = body->baseRotation;
        }
        if ((body->flags178 & 0x20000) && (parent = body->parent) != NULL) {
            if (parent->flags8C & 0x10) {
                body->flags8C |= 0x10;
            } else {
                body->flags8C &= ~0x10;
            }
            body->group = parent->group;
        }
        body->flags174 &= 0xFFFF0000;
    }
}
