#include "game.h"

typedef struct Actor {
    u8 pad0[0x60];
    GameVec3 position;
    u8 pad6C[0x91 - 0x6C];
    u8 state91;
    u8 pad92[0x94 - 0x92];
    u8 state94;
    u8 pad95[0x7B0 - 0x95];
    f32 speed7B0;
} Actor;

/* Moves the actor down (states 1 and 2) or up (states 3 and 4): the speed at 0x7B0 grows by 0.5 a frame up to 57.5 and
   then falls back to 0. An actor of type 0x1B or 0x24 that leaves the range -1250..1250 comes back in at the other
   end. */
void fn_800ECE84(Actor *self)
{
    switch (self->state91) {
    case 0:
        if (lbl_803381B0->flagsA90 & 0x10000) {
            self->state91 = 1;
        }
        break;
    case 1:
        if (self->speed7B0 < 57.5f) {
            self->speed7B0 += 0.5f;
        } else {
            self->state91++;
        }
        self->position.y -= self->speed7B0;
        break;
    case 2:
        if (self->speed7B0 > 0.5f) {
            self->speed7B0 -= 0.5f;
        } else {
            self->speed7B0 = 0.0f;
            self->state91 = 0;
        }
        self->position.y -= self->speed7B0;
        break;
    case 3:
        if (self->speed7B0 < 57.5f) {
            self->speed7B0 += 0.5f;
        } else {
            self->state91++;
        }
        self->position.y += self->speed7B0;
        break;
    case 4:
        if (self->speed7B0 > 0.5f) {
            self->speed7B0 -= 0.5f;
        } else {
            self->speed7B0 = 0.0f;
            self->state91 = 0;
        }
        self->position.y += self->speed7B0;
        break;
    }

    /* Two equal cases, not one with two labels: the compiler merges the code but keeps both compares (matching). */
    switch (self->state94) {
    case 0x1B:
        if (self->position.y >= 1250.0f) {
            self->position.y = self->position.y - 1250.0f + -1250.0f;
        }
        if (self->position.y <= -1250.0f) {
            self->position.y = 1248.0f - (-1250.0f - self->position.y);
        }
        break;
    case 0x24:
        if (self->position.y >= 1250.0f) {
            self->position.y = self->position.y - 1250.0f + -1250.0f;
        }
        if (self->position.y <= -1250.0f) {
            self->position.y = 1248.0f - (-1250.0f - self->position.y);
        }
        break;
    }
}
