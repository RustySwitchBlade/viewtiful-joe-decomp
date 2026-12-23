#include "game.h"

typedef struct EffectParams {
    u8 pad0[0xC];
    s16 timer;
    u8 padE[6];
    GameVec3 start;
} EffectParams;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x59];
    u8 substate;
    u8 padA6[0xE];
    f32 valueB4;
    u8 padB8[0xC];
    f32 valueC4;
    u8 padC8[2];
    u8 kind;
    u8 padCB[5];
    u32 flagsD0;
    u8 padD4[0x18];
    f32 valueEC;
    f32 valueF0;
    u8 padF4[0x20];
    EffectParams params;
    u8 pad134[0xF0];
    u16 value224;
    u16 value226;
    u8 pad228[8];
    f32 value230;
    f32 value234;
    u8 pad238[0xC];
    f32 value244;
} Effect;

extern s32 lbl_80221198[5];

void fn_800C5758(Effect *);
void fn_80005378(s32, s32, f32);
void fn_80129D10(s32, u16);

/* Kind 1 moves the object 320 units along x; kinds 2 and 3 count value244 down from 10 to 1 while valueB4
   rises to 255; kind 4 moves valueB4 up and down. */
void fn_800CE1B4(Effect *effect)
{
    EffectParams *params = &effect->params;
    s32 index;

    fn_800C5758(effect);
    switch (effect->kind) {
    case 1:
        switch (effect->substate) {
        case 0:
            params->start = effect->position;
            params->timer = effect->kind * 4;
            effect->substate++;
            break;
        case 1:
            if (--params->timer <= 0) {
                effect->substate++;
            }
            break;
        case 2:
            effect->position.x += 40.0f;
            if (effect->position.x >= params->start.x + 320.0f) {
                effect->position.x = params->start.x + 320.0f;
                effect->substate++;
            }
            break;
        }
        break;
    case 2:
    case 3:
        switch (effect->substate) {
        case 0:
            effect->flagsD0 |= 0x4000;
            effect->value226 = 2;
            effect->value244 = 10.0f;
            effect->valueB4 = 1.0f;
            effect->value230 = effect->valueEC * 0.5f;
            effect->value234 = effect->valueF0 * 0.5f;
            params->timer = 0;
            effect->substate++;
            break;
        case 1:
            effect->value244 = params->timer * -9.0f / 20.0f + 10.0f;
            effect->valueB4 = params->timer * 254 / 20 + 1;
            if (++params->timer > 19) {
                effect->value244 = 1.0f;
                effect->valueB4 = 255.0f;
                fn_80005378(2, 5, 10.0f);
                index = 0;
                if (effect->value224 == 0x8B) index = 1;
                if (effect->value224 == 0x8C) index = 2;
                if (effect->value224 == 0x8D) index = 3;
                if (effect->value224 == 0x8E) index = 4;
                if (effect->kind == 2) {
                    fn_80129D10(0, lbl_80221198[index]);
                    fn_80129D10(0, 0x68);
                } else {
                    fn_80129D10(0, 0x22);
                }
                effect->substate++;
            }
            break;
        }
        break;
    case 4:
        switch (effect->substate) {
        case 0:
            params->timer = 0x10;
            effect->valueB4 = 16.0f;
            effect->substate++;
            break;
        case 1:
            effect->valueB4 += (s8)params->timer;
            if ((u8)effect->valueB4 >= 0xF0) {
                params->timer = -0x10;
            } else if ((u8)effect->valueB4 <= 0x10) {
                params->timer = 0x10;
            }
            break;
        }
        break;
    }
    if (lbl_803381B0->flagsA8C & 0x4000000) {
        effect->valueC4 = 0.9f;
    }
}
