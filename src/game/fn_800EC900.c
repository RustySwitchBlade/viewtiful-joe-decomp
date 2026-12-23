#include "game.h"

typedef struct Actor {
    u8 pad0[0x60];
    GameVec3 position;
    u8 pad6C[0x70 - 0x6C];
    f32 angle70;
    u8 pad74[0x91 - 0x74];
    u8 state91;
    u8 pad92[0xAC - 0x92];
    f32 angleAC;
    f32 angleB0;
    u8 padB4[0x304 - 0xB4];
    s32 value304;
} Actor;

#define PI 3.1415927f

f64 fn_801B5398(f64);
s32 fn_80129D10(s32, s32);
void fn_800E9730(s32 id, const GameVec3 *delta, int mode, u32 flags);

/* Swings angle70 by 20 degrees around angleAC. While the bit 0x02000000 of the game's flags at 0xA90 is set, the actor
   goes to the height 850 and is lowered to 0; when the bit is cleared it is raised to 850 again. */
void fn_800EC900(Actor *self)
{
    f32 step = lbl_803381B0->value52484;
    GameVec3 delta;

    self->angleB0 += step;
    if (self->angleB0 >= 360.0f) {
        self->angleB0 -= 360.0f;
    }
    self->angle70 = self->angleAC + fn_801B5398(self->angleB0 * PI / 180.0f) * (20.0f * PI / 180.0f);

    switch (self->state91) {
    case 0:
        if (lbl_803381B0->flagsA90 & 0x02000000) {
            self->state91++;
            self->position.y = 850.0f;
        }
        break;
    case 1:
        delta.x = 0.0f;
        delta.y = -(step * (850.0f / 90.0f));
        delta.z = 0.0f;
        fn_800E9730(self->value304, &delta, 1, 0);
        self->position.y += delta.y;
        if (self->position.y <= 0.0f) {
            self->position.y = 0.0f;
            fn_80129D10(1, 1);
            self->state91++;
        }
        break;
    case 2:
        if (!(lbl_803381B0->flagsA90 & 0x02000000)) {
            self->state91++;
            self->position.y = 0.0f;
        }
        break;
    case 3:
        delta.x = 0.0f;
        delta.y = step * (850.0f / 90.0f);
        delta.z = 0.0f;
        fn_800E9730(self->value304, &delta, 1, 0);
        self->position.y += delta.y;
        if (self->position.y >= 850.0f) {
            self->position.y = 850.0f;
            fn_80129D10(1, 1);
            self->state91 = 0;
        }
        break;
    }
}
