#include "game.h"

typedef struct DropParams {
    u8 pad0[0xC];
    f32 floorX;
    u8 pad10[0x10];
    f32 shrink;
    u16 delay;
} DropParams;

typedef struct Dropper {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0xC];
    GameVec3 velocity;
    u8 pad64[0x34];
    f32 scale;
    u8 pad9C[0xA];
    u8 substate;
    u8 padA7[9];
    f32 valueB0;
    u8 padB4[0x60];
    DropParams params;
} Dropper;

void fn_800CE620(Dropper *dropper)
{
    DropParams *params = &dropper->params;

    dropper->valueB0 = 0.0f;
    switch (dropper->substate) {
    case 0:
        dropper->position.x -= dropper->velocity.x;
        if (--params->delay & 0x8000) {
            dropper->substate++;
        }
        break;
    case 1:
        if (dropper->position.x > params->floorX) {
            dropper->velocity.x -= 1.0f;
        }
        if (dropper->velocity.x < 0.0f) {
            dropper->substate++;
        }
        break;
    case 2:
        dropper->velocity.x = -5.0f;
        params->shrink = (dropper->scale - 1.0f) / 20.0f;
        dropper->substate++;
        break;
    case 3:
        dropper->scale -= params->shrink;
        if (dropper->scale < 1.0f) {
            dropper->scale = 1.0f;
        }
        dropper->velocity.x += 0.25f;
        if (dropper->velocity.x > 0.0f) {
            dropper->velocity.x = 0.0f;
            dropper->substate++;
        }
    case 4:
        if (lbl_803381B0->flagsA8C & 0x800000) {
            dropper->substate++;
        }
        break;
    }
}
