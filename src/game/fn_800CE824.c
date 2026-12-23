#include "game.h"

typedef struct RiseParams {
    u8 pad0[0xC];
    f32 floorX;
    u8 pad10[0x14];
    u16 delay;
    u16 hold;
} RiseParams;

typedef struct Riser {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0xC];
    GameVec3 velocity;
    u8 pad64[0x18];
    f32 height;
    u8 pad80[8];
    f32 speed;
    u8 pad8C[0x1A];
    u8 substate;
    u8 padA7[0x6D];
    RiseParams params;
} Riser;

void fn_80129D10(s32, s32);

void fn_800CE824(Riser *riser)
{
    RiseParams *params = &riser->params;

    switch (riser->substate) {
    case 0:
        riser->position.x -= riser->velocity.x;
        if (--params->delay & 0x8000) {
            riser->substate++;
        }
        break;
    case 1:
        if (riser->position.x > params->floorX) {
            riser->velocity.x -= 1.0f;
        }
        if (riser->velocity.x < 0.0f) {
            riser->velocity.x = 0.0f;
            riser->substate++;
        }
        break;
    case 2:
        if (--params->hold & 0x8000) {
            riser->speed += 40.0f;
            riser->substate++;
        }
        break;
    case 3:
        if (riser->height > 4096.0f) {
            riser->height = 4096.0f;
            riser->speed = 0.0f;
            fn_80129D10(0, 0x92);
            lbl_803381B0->flagsA8C |= 0x800000;
            riser->substate++;
        }
        break;
    case 4:
        break;
    }
}
