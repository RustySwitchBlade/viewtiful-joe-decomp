#include "game.h"
#include "game_entity.h"

typedef struct GrabEntry {
    u8 frame0;
    u8 frame1;
    u8 move2;
    u8 byte3;
    u8 pad4;
    u8 sound5;
    u8 pad6;
    u8 sound7;
} GrabEntry;

/* The record fn_800DD9A0 takes. */
typedef struct DamageRecord {
    u8 pad0[0x2E];
    u8 part2E; /* the part fn_800EA618 attaches the hit to */
    u8 pad2F[0x38 - 0x2F];
} DamageRecord;

extern GrabEntry lbl_80216820[];
extern DamageRecord lbl_8021E5D4;
extern DamageRecord lbl_8021E60C;

f32 fn_80032E28(GameEntity *);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
s32 fn_8019D630(void);
void fn_8003B2D8(void *, s32);
void fn_800B32FC(void *thing, void (*callback)(void *, s32), u16 duration, u32 limit);
void fn_800B33B8(GameEntity *);
int fn_800A42C4(GameEntity *, u32, int, u32, int);
int fn_80129E1C(GameEntity *, int, int);
void fn_800A1780(GameEntity *, const GameVec3 *, f32);
int fn_800E36CC(GameEntity *);
void fn_800FE664(GameEntity *, const GrabEntry *);
int fn_800FE6DC(GameEntity *, const GrabEntry *, int);
int fn_800FAC90(GameEntity *, int, f32);
void fn_800FAD58(int, GameEntity *);
void fn_800DD9A0(GameEntity *, const void *);
void fn_800FE8C0(GameEntity *, s32, s32);

/* Turns the entity towards the angle fn_80032E28 returns, then runs its five states: 0 sets state93
   to 0 or 1 from fn_8019D630 and starts one of two moves, 1 waits until the entity is above
   referenceY or valueA4 passes 12, 2 waits for flag 0x10000 of flags174 and passes entry state93 of
   lbl_80216820 to fn_800FE664, 3, while fn_800FE6DC returns nonzero, tests the player with
   fn_800FAC90 and passes one of two damage records to fn_800DD9A0, 4 waits for the flag again and
   calls fn_800FE8C0 by state94. */
void fn_800B2EBC(GameEntity *self)
{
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
    case 0: {
        GameVec3 velocity;

        if (self->state94 == 4) {
            self->state830 = 0xff;
            self->flagsA24 |= 2;
        }
        self->state93 = fn_8019D630() & 1;
        if (self->state94 == 0xa9) {
            fn_800B32FC(self, fn_8003B2D8, 1000, 0);
        }
        velocity.x = 0.0f;
        if (self->state93 == 0) {
            fn_800A42C4(self, 0x2d, 0, 4, 5);
            fn_80129E1C(self, 7, 0);
            velocity.y = 30.0f;
        } else {
            fn_800A42C4(self, 0x2c, 0, 4, 5);
            fn_80129E1C(self, 4, 0);
            velocity.y = 110.0f;
        }
        if (self->transform.rotation.y > GAME_PI / 2) {
            velocity.z = -65.0f;
        } else {
            velocity.z = 65.0f;
        }
        self->valueA4 = 0.0f;
        fn_800A1780(self, &velocity, 1.1f);
        self->state92++;
    }
        /* falls through */
    case 1:
        fn_800E36CC(self);
        if (self->transform.position.y > self->referenceY || self->valueA4 > 12.0f) {
            self->state92++;
        }
        self->angle2EC = self->transform.rotation.y;
        break;
    case 2:
        fn_800E36CC(self);
        if (self->flags174 & 0x10000) {
            fn_800FE664(self, &lbl_80216820[self->state93]);
            fn_80129E1C(self, 0x2e, 0);
            self->value796 = 0;
            self->state92++;
        }
        self->angle2EC = self->transform.rotation.y;
        break;
    case 3:
        if (fn_800FE6DC(self, &lbl_80216820[self->state93], self->value796)) {
            int target = fn_800FAC90(self, self->state93, 40000.0f);

            if (target > 0) {
                if (self->value796 == 0) {
                    fn_800FAD58(target, self);
                }
                if (self->state94 == 0xa9) {
                    fn_800B33B8(self);
                }
                if (self->state94 == 4) {
                    self->state830 = 0;
                    self->flagsA24 &= ~2;
                }
                self->value796 = 1;
                self->state92++;
            }
            if (self->state93 == 0) {
                DamageRecord *record = &lbl_8021E60C;

                if (self->angle2EC == 0.0f) {
                    record->part2E = 0x10;
                } else {
                    record->part2E = 0x13;
                }
                fn_800DD9A0(self, record);
            } else {
                DamageRecord *record = &lbl_8021E5D4;

                if (self->angle2EC == 0.0f) {
                    record->part2E = 7;
                } else {
                    record->part2E = 0xb;
                }
                fn_800DD9A0(self, record);
            }
        }
        /* falls through */
    case 4:
        fn_800E36CC(self);
        if (self->flags174 & 0x10000) {
            if (self->state94 == 0xa9) {
                fn_800FE8C0(self, 1, 0);
            } else if (self->state94 == 4) {
                fn_800FE8C0(self, 1, 0x10);
                self->state830 = 0;
            }
        }
        break;
    }
}
