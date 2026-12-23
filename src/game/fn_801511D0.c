#include "game.h"

/* The 0xA88-byte entities Game+8 points at, as far as this file uses them. */
typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x91 - 0x90];
    u8 state91;
    u8 pad92[0x94 - 0x92];
    u8 type94;
    u8 pad95[0x184 - 0x95];
    GameVec3 position184;
    GameVec3 rotation190;
    u8 pad19C[0x7AC - 0x19C];
    GameVec3 spin7AC;
    GameVec3 velocity7B8;
    u8 pad7C4[0xA88 - 0x7C4];
} EntityA88;

typedef struct {
    u8 pad0[8];
    EntityA88 *entities8;
    u8 padC[0x3C - 0xC];
    u32 count3C;
} GameEntitiesA88;
#define GAME_ENTITIES ((GameEntitiesA88 *)lbl_803381B0)

f32 fn_8019D6A4(void);
f32 fn_8019D704(void);
void PSVECScale(const GameVec3 *, GameVec3 *, f32);
void PSVECAdd(const GameVec3 *, const GameVec3 *, GameVec3 *);

/* Steps the active entities of types 0xAA-0xAE. State 0 picks a random velocity and spin; state 1
   lowers the velocity's y and x, with the lower limits -10 and 10, and adds the spin and the
   velocity, scaled by step, to the rotation and the position. */
void fn_801511D0(f32 step) {
    EntityA88 *e;
    GameVec3 velocity;
    GameVec3 spin;

    for (e = GAME_ENTITIES->entities8; e < GAME_ENTITIES->entities8 + GAME_ENTITIES->count3C; e++) {
        if ((e->flags8C & 1) && (e->type94 >= 0xAA && e->type94 <= 0xAE)) {
            switch (e->state91) {
            case 0:
                e->velocity7B8.x = -(fn_8019D6A4() * 10.0f);
                e->velocity7B8.y = fn_8019D704() * 10.0f;
                e->velocity7B8.z = fn_8019D704() * 10.0f;
                e->spin7AC.y = fn_8019D704() * 10.0f * 3.1415927f / 180.0f;
                e->spin7AC.z = fn_8019D704() * 10.0f * 3.1415927f / 180.0f;
                e->state91++;
                break;
            case 1:
                e->velocity7B8.y -= step * 0.2f;
                if (e->velocity7B8.y < -10.0f) {
                    e->velocity7B8.y = -10.0f;
                }
                e->velocity7B8.x -= step * 0.1f;
                if (e->velocity7B8.x < 10.0f) {
                    e->velocity7B8.x = 10.0f;
                }
                PSVECScale(&e->spin7AC, &spin, step);
                PSVECScale(&e->velocity7B8, &velocity, step);
                PSVECAdd(&e->rotation190, &spin, &e->rotation190);
                PSVECAdd(&e->position184, &velocity, &e->position184);
                break;
            }
        }
    }
}
