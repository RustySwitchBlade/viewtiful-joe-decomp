#include "game.h"

/* The entity as this function sees it, with the fields game_entity.h does not name. */
typedef struct Mover {
    GameTransform transform;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90;
    u8 state91;
    u8 state92;
    u8 pad93[0x9C - 0x93];
    s16 index9C;
    u8 pad9E[0xA4 - 0x9E];
    f32 valueA4;
    u8 padA8[0x19C - 0xA8];
    GameVec3 vector19C;
    u8 pad1A8[0x214 - 0x1A8];
    f32 angle214;
    u8 pad218[0x25C - 0x218];
    GameVec3 position25C;
    u8 pad268[0x277 - 0x268];
    u8 alpha277;
    u8 pad278[0x2D4 - 0x278];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x774 - 0x2F0];
    GameWorldObject *object774;
    u8 pad778[0x7A8 - 0x778];
    u32 flags7A8;
    u8 pad7AC[0x7E7 - 0x7AC];
    u8 state7E7;
    u8 pad7E8[0x9BC - 0x7E8];
    s16 count9BC;
    u8 pad9BE[0x9C2 - 0x9BE];
    s16 count9C2;
    u8 pad9C4[0xA24 - 0x9C4];
    GameVec3 pointA24;
    GameVec3 pointA30;
    GameVec3 pointA3C;
    s32 valueA48;
} Mover;

/* Offsets from the player's position, picked by index9C. */
extern GameVec3 lbl_8021E4DC[4];

f32 fn_80032E28(Mover *);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
int fn_800A42C4(Mover *, u32, int, u32, int);
void fn_800E36CC(Mover *);
void fn_800B3608(Mover *);
void fn_800FE8C0(Mover *, s32, s32);
s32 fn_8019D630(void);
void PSMTXRotRad(GameMatrix, char, f32);
void PSMTXMultVec(GameMatrix, GameVec3 *, GameVec3 *);
void PSVECAdd(GameVec3 *, GameVec3 *, GameVec3 *);

#define PLAYER ((Mover *)&lbl_802C6280)

/* Turns the entity towards the angle fn_80032E28 returns, then runs its five states: 0 sets
   flags, 1 lowers alpha277 to 0, 2 waits, picks one of four offsets from the player and stores
   two points built from it, 3 places the entity at that offset, 20 further out in z and
   mirrored in z unless pointA3C equals pointA30, or, for two values of state91, somewhere else,
   4 raises alpha277 to 0xff and picks the next state from state91. */
void fn_800B2854(Mover *self)
{
    Mover *player = PLAYER;
    f32 dt = lbl_803381B0->value52484;

    self->angle2EC = fn_80032E28(self);
    self->transform.rotation.y += fn_800E93E8(self->transform.rotation.y, self->angle2EC, dt * 0.10471976f);
    while (self->transform.rotation.y >= GAME_PI) {
        self->transform.rotation.y -= GAME_TAU;
    }
    while (self->transform.rotation.y <= -GAME_PI) {
        self->transform.rotation.y += GAME_TAU;
    }
    self->valueA4 += dt;
    switch (self->state92) {
    case 0:
        fn_800A42C4(self, 0x8000000E, 0, 1, 6);
        self->valueA4 = 0.0f;
        self->flags8C = (self->flags8C | 0x14) & ~0x9700;
        self->object774->flagsD0 |= 0x1000;
        self->state7E7 = 1;
        self->flags7A8 |= 0x30;
        self->state92++;
        break;
    case 1:
        fn_800E36CC(self);
        if (self->alpha277 < 7) {
            self->alpha277 = 0;
        } else {
            self->alpha277 -= 7;
        }
        if (self->valueA4 > 20.0f) {
            fn_800B3608(self);
            self->alpha277 = 0;
            self->valueA4 = 0.0f;
            self->state92++;
        }
        break;
    case 2:
        if (self->valueA4 > 2.0f) {
            GameVec3 base;
            GameVec3 offset;
            GameMatrix m;

            if (self->state91 == 0x1d && self->count9BC != 0) {
                break;
            }
            if (self->state91 == 0xd) {
                self->index9C = fn_8019D630() & 1;
            } else {
                self->index9C = (fn_8019D630() & 1) + 2;
            }
            /* Not through the local: the original loads the player's address again here. */
            base = PLAYER->vector19C;
            base.y += 100.0f;
            offset = lbl_8021E4DC[self->index9C];
            PSMTXRotRad(m, 'y', player->angle214);
            PSMTXMultVec(m, &offset, &offset);
            PSVECAdd(&base, &offset, &offset);
            self->flags8C |= 0x01000000;
            self->valueA48 = 12;
            self->pointA24 = base;
            self->pointA30 = offset;
            self->flags7A8 |= 1;
            self->state92++;
        }
        break;
    case 3: {
        f32 dz = !(self->index9C & 1) ? 20.0f : -20.0f;

        if (self->pointA3C.x == self->pointA30.x && self->pointA3C.y == self->pointA30.y
            && self->pointA3C.z == self->pointA30.z) {
            self->transform.position = player->transform.position;
            self->transform.position.y += lbl_8021E4DC[self->index9C].y;
            self->transform.position.z += lbl_8021E4DC[self->index9C].z + dz;
        } else {
            self->transform.position = player->transform.position;
            self->transform.position.y += lbl_8021E4DC[self->index9C].y;
            self->transform.position.z -= lbl_8021E4DC[self->index9C].z + dz;
        }
        if (self->state91 == 0x18) {
            f32 period;

            self->transform.position.x = 0.0f;
            self->transform.position.y = 500.0f;
            period = lbl_803381B0->period;
            self->transform.position.z = player->transform.position.z
                + (fn_8019D630() & 1 ? -period / 3.0f : period / 3.0f);
        } else if (self->state91 == 0x1c) {
            self->transform.position.x = 0.0f;
            self->transform.position.y = 880.0f;
            self->transform.position.z = player->transform.position.z + (fn_8019D630() & 1 ? -500.0f : 500.0f);
        }
        self->position25C = self->transform.position;
        self->alpha277 = 0;
        self->state92++;
        break;
    }
    case 4:
        if (self->alpha277 > 0xf8) {
            self->alpha277 = 0xff;
            self->flags7A8 &= ~0x10;
            self->flags8C |= 0x9700;
            self->flags8C &= ~0x10;
            self->object774->flagsD0 &= ~0x1000;
            switch (self->state91) {
            case 0x24:
                if (self->transform.position.y > self->referenceY) {
                    fn_800FE8C0(self, 1, 0x17);
                    break;
                }
                /* falls through */
            case 0xd:
                fn_800FE8C0(self, 1, 0xe);
                break;
            case 0x18:
                self->count9C2 = 0;
                fn_800FE8C0(self, 1, 5);
                break;
            case 0x1c:
                fn_800FE8C0(self, 1, 9);
                break;
            case 0xf:
            case 0x1d:
            default:
                fn_800FE8C0(self, 1, 1);
                break;
            case 0x25:
                fn_800FE8C0(self, 1, 0x12);
                break;
            }
        } else {
            self->alpha277 += 7;
        }
        break;
    }
}
