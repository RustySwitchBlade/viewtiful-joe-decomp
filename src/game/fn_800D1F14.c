#include "game.h"
#include "game_entity.h"

typedef f32 Mtx34[3][4];

/* The state this effect keeps behind the common object header. */
typedef struct TrailState {
    u8 pad0[0x3C];
    f32 timer;
    GameVec3 angle;      /* degrees */
    GameVec3 trail[16];  /* trail[0] is the newest position */
} TrailState;

typedef struct Effect {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x58 - 0x4C];
    GameVec3 vector58;
    u8 pad64[0x88 - 0x64];
    f32 value88;
    Mtx34 *matrix8C;
    u8 pad90[0x98 - 0x90];
    f32 value98;
    u8 pad9C[0xA8 - 0x9C];
    f32 valueA8;
    f32 valueAC;
    f32 valueB0;
    f32 valueB4;
    u8 padB8[0xC4 - 0xB8];
    f32 valueC4;
    u8 padC8[0xCA - 0xC8];
    u8 valueCA;
    u8 padCB[0xD0 - 0xCB];
    u32 flagsD0;
    u8 padD4[0x10C - 0xD4];
    u32 flags10C;
    u8 pad110[0x114 - 0x110];
    TrailState state;
    u8 pad220[0x228 - 0x220];
    f32 value228;
    u8 pad22C[0x25C - 0x22C];
    Mtx34 *matrix25C;
} Effect;

void fn_800C5758(Effect *);
Effect *fn_800C503C(s32, s32, s32, s32);
void PSMTXMultVec(Mtx34, GameVec3 *, GameVec3 *);
void PSVECSubtract(GameVec3 *, GameVec3 *, GameVec3 *);
void PSVECScale(GameVec3 *, GameVec3 *, f32);
f32 fn_800E90A4(const GameVec3 *, const GameVec3 *);
void fn_800EA3D0(GameVec3 *, GameVec3 *);
f32 sqrtf(f32);
f64 fn_801B5398(f64);
f32 fn_8019D6A4(void);
f32 fn_8019D704(void);

/* Records the position in a 16-entry trail and derives three values from the sines of
   three angles, of which y and z advance while valueCA is 0 and x and z otherwise. While
   flagsA8C bit 0x8000 is clear and valueCA is 0, it also creates an object of type 0x812F
   each time the timer reaches 4. */
void fn_800D1F14(Effect *effect)
{
    TrailState *state = &effect->state;
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameVec3 direction;
    GameVec3 position;
    f32 distance;
    s16 i;

    fn_800C5758(effect);
    position = effect->position;
    if (effect->flagsD0 & 0x10) {
        PSMTXMultVec(*effect->matrix8C, &effect->position, &position);
    }
    if (effect->flagsD0 & 0x40) {
        PSMTXMultVec(*effect->matrix25C, &effect->position, &position);
    }
    for (i = 15; i > 0; i--) {
        state->trail[i] = state->trail[i - 1];
    }
    state->trail[0] = position;
    distance = sqrtf(fn_800E90A4(&position, &state->trail[1]));
    PSVECSubtract(&state->trail[1], &position, &direction);
    fn_800EA3D0(&direction, &direction);
    PSVECScale(&direction, &direction, 2.0f);
    if (effect->valueCA == 0) {
        state->angle.y += step * 10.0f;
        state->angle.z += step * 15.0f;
        if (state->angle.x >= 360.0f) {
            state->angle.x = 0.0f;
        }
        if (state->angle.y >= 360.0f) {
            state->angle.y = 0.0f;
        }
        if (state->angle.z >= 360.0f) {
            state->angle.z = 0.0f;
        }
    } else {
        state->angle.x += step * 8.0f;
        state->angle.z += step * 4.0f;
        if (state->angle.x >= 360.0f) {
            state->angle.x = 0.0f;
        }
        if (state->angle.y >= 360.0f) {
            state->angle.y = 0.0f;
        }
        if (state->angle.z >= 360.0f) {
            state->angle.z = 0.0f;
        }
    }
    effect->valueA8 = fn_801B5398(state->angle.x * 3.14159274f / 180.0f) * 112.0 + 128.0;
    effect->valueAC = fn_801B5398(state->angle.y * 3.14159274f / 180.0f) * 112.0 + 128.0;
    effect->valueB0 = fn_801B5398(state->angle.z * 3.14159274f / 180.0f) * 112.0 + 128.0;
    if (!(lbl_803381B0->flagsA8C & 0x8000)) {
        effect->valueB4 += step * 5.0f;
        if (effect->valueB4 >= 254.0f) {
            effect->valueB4 = 254.0f;
        }
        state->timer += step;
        if (effect->valueCA == 0 && (s32)state->timer > 3) {
            Effect *child;

            state->timer = 0.0f;
            child = fn_800C503C(0x812F, 0, player->value84, 6);
            if (child != 0) {
                child->position.x = -19.0f;
                child->position.z = -4.0f;
                child->position.y = 3.0f;
                child->value98 = fn_8019D6A4() * 0.6f * effect->value98;
                if (child->value98 == 0.0f) {
                    child->value98 = effect->value98 * 0.05f;
                }
                if (distance < 2.0f) {
                    child->vector58.z = fn_8019D704() * 4.5f * effect->value98 + child->value98;
                    child->vector58.x = fn_8019D704() * 4.5f * effect->value98 + child->value98;
                    child->vector58.y = fn_8019D704() * 4.5f * effect->value98 + child->value98;
                } else {
                    child->vector58.x = direction.x;
                    child->vector58.y = direction.y;
                    child->vector58.z = direction.z;
                }
                child->flags10C = 0x1040100;
                child->valueA8 = effect->valueA8;
                child->valueAC = effect->valueAC;
                child->valueB0 = effect->valueB0;
                child->valueB4 = 254.0f;
                child->value228 = 60.0f;
                child->valueC4 = 0.95f;
                child->value88 = fn_8019D704() * 10.0f;
                child->flagsD0 |= 0x4000;
            }
        }
    } else {
        effect->value88 += effect->value88 * 0.3f * step;
        effect->value98 += step * 0.04f;
        effect->valueC4 = 0.9f;
    }
}
