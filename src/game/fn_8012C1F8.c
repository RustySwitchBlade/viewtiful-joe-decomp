/* Turns the object towards Game's position19E8, steps its alpha277 fade by state91 (raise it to 0x80, wait for
   bit 0x8000 of flagsA8C, lower it again), and scrolls its matrix27C in the way state95 selects. */
#include "game.h"

typedef struct Actor {
    u8 pad0[0x6C];
    GameVec3 rotation;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 pad92[0x95 - 0x92];
    u8 state95;
    u8 pad96[0xA4 - 0x96];
    f32 valueA4;
    f32 valueA8;
    u8 padAC[0x178 - 0xAC];
    u32 flags178;
    u8 pad17C[0x19C - 0x17C];
    GameVec3 vector19C;
    u8 pad1A8[0x277 - 0x1A8];
    u8 alpha277;
    u8 pad278[0x27C - 0x278];
    f32 matrix27C[3][4];
} Actor;

f32 fn_800E91BC(const GameVec3 *, const GameVec3 *);
void PSMTXTrans(f32 (*)[4], f32, f32, f32);

void fn_8012C1F8(Actor *actor)
{
    if (actor == NULL) {
        return;
    }
    actor->rotation.y = fn_800E91BC(&actor->vector19C, &lbl_803381B0->position19E8);
    switch (actor->state91) {
    case 0:
        if (actor->alpha277 < 0x80) {
            actor->alpha277++;
        } else {
            actor->state91++;
        }
        break;
    case 1:
        if (lbl_803381B0->flagsA8C & 0x8000) {
            actor->state91++;
        }
        break;
    case 2:
        if (actor->alpha277 > 8) {
            actor->alpha277 -= 8;
        } else {
            actor->flags8C &= ~4;
            actor->state91++;
        }
        break;
    }
    switch (actor->state95) {
    case 0:
        actor->flags178 |= 0x10;
        actor->valueA4 += 0.01f;
        if (actor->valueA4 > 1.0f) {
            actor->valueA4 = 0.0f;
        }
        PSMTXTrans(actor->matrix27C, -actor->valueA4, -actor->valueA4, 1.0f);
        break;
    case 1:
        actor->flags178 |= 0x10;
        actor->valueA4 += 0.005f;
        if (actor->valueA4 > 1.0f) {
            actor->valueA4 = 0.0f;
        }
        PSMTXTrans(actor->matrix27C, 0.0f, -actor->valueA4, 1.0f);
        break;
    case 2:
        actor->flags178 |= 0x10;
        actor->valueA4 += 0.002f;
        if (actor->valueA4 > 1.0f) {
            actor->valueA4 = 0.0f;
        }
        actor->valueA8 += 0.001f;
        if (actor->valueA8 > 1.0f) {
            actor->valueA8 = 0.0f;
        }
        PSMTXTrans(actor->matrix27C, actor->valueA8, -actor->valueA4, 1.0f);
        break;
    }
}
