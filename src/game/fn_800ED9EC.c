/* fn_800ED9EC steps an entity through three states. State 0 runs fn_800EDE94 until the bit valueA2 is set in the
   work area's flags at 0xAB0; state 1 moves the entity up by push.y a frame until it is 2300 above value7B0;
   state 2 updates its flags at 0x17C, swapping two pairs of them each time timerA4 runs out. fn_800EDDDC moves the
   player and the entities of type 0 and 8 by the same push.y, each only if its flags7E8 is negative. */
#include "game.h"

typedef struct Actor {
    u8 pad0[0x60];
    GameVec3 position;
    u8 pad6C[0x70 - 0x6C];
    f32 angle70;
    u8 pad74[0x90 - 0x74];
    u8 kind90;
    u8 state91;
    u8 state92;
    u8 state93;
    u8 state94;
    u8 id95;
    u8 pad96[0x9C - 0x96];
    s16 index9C;
    u8 pad9E[0xA2 - 0x9E];
    s16 valueA2;
    f32 timerA4;
    u8 padA8[0x17C - 0xA8];
    u32 flags17C[2];
    u8 pad184[0x250 - 0x184];
    u8 link250[0x2D0 - 0x250];
    s32 value2D0;
    u8 pad2D4[0x304 - 0x2D4];
    s32 value304;
    u8 pad308[0x770 - 0x308];
    f32 *values770;
    u8 pad774[0x784 - 0x774];
    struct Actor *next784;
    u8 pad788[0x790 - 0x788];
    u32 flags790;
    u8 pad794[0x7A8 - 0x794];
    u32 flags7A8;
    u8 pad7AC[0x7B0 - 0x7AC];
    f32 value7B0;
    u8 pad7B4[0x7E8 - 0x7B4];
    s32 flags7E8;
    u8 pad7EC[0x81C - 0x7EC];
    struct Actor *object81C;
    struct Actor *object820;
    u8 pad824[0xB28 - 0x824];
    struct Actor *objectB28;
} Actor;

typedef struct WorkArea {
    u8 pad0[0xA90];
    u32 flagsA90;
    u8 padA94[0xAB0 - 0xA94];
    u32 flagsAB0[8];
    u8 padAD0[0xC78 - 0xAD0];
    Actor *entitiesC78;
    u8 padC7C[0x52484 - 0xC7C];
    f32 value52484;
} WorkArea;

#define GAME ((WorkArea *)lbl_803381B0)
#define BIT_TEST(bits, n) ((bits)[(n) >> 5] & (0x80000000 >> ((n) & 31)))
#define BIT_SET(bits, n) ((bits)[(n) >> 5] |= 0x80000000 >> ((n) & 31))
#define BIT_CLEAR(bits, n) ((bits)[(n) >> 5] &= ~(0x80000000 >> ((n) & 31)))

const GameVec3 lbl_802024A4 = {0.0f, 10.0f, 0.0f};

Actor *fn_8009F8A4(s32, s32);
s32 fn_80129D10(s32, s32);
void fn_8018B180(s32, s32);
void *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void fn_800E9730(s32 id, const GameVec3 *delta, int mode, u32 flags);
void fn_800EA618(void *, Actor *, s32);
void fn_8019C7CC(void *);
void fn_800EDDDC(Actor *self);
void fn_800EDE94(Actor *self);
void fn_800EE084(Actor *self);
void fn_800EE210(Actor *self);

void fn_800ED9EC(Actor *self)
{
    GameVec3 push = lbl_802024A4;
    f32 dt = GAME->value52484;
    Actor *obj;
    Actor *effect;
    s16 i;

    fn_800EE210(self);
    switch (self->state91) {
    case 0:
        fn_800EDE94(self);
        if (BIT_TEST(GAME->flagsAB0, self->valueA2)) {
            GAME->flagsA90 |= 0x10000;
            obj = fn_8009F8A4(0x30, self->id95);
            if (obj != NULL) {
                obj->kind90 = 1;
                obj->state91 = 1;
                obj->state92 = 3;
                obj->flags790 &= ~0x4000;
            }
            obj = fn_8009F8A4(0x31, self->id95);
            if (obj != NULL) {
                obj->kind90 = 1;
                obj->state91 = 2;
                obj->state92 = 3;
            }
            fn_80129D10(1, 2);
            self->index9C = 0;
            self->state91++;
            self->state92 = 0;
            fn_8018B180(self->value2D0, 1);
            effect = fn_800F47C8(-1, 3, 0x74, 0, 0xFF, 0.0f, 0.0f, 150.0f, 0.0f, 0x202, 0);
            if (effect != NULL) {
                obj = self->object81C;
                if (self->state94 == 0x1C) {
                    effect->position.z = obj->position.z - 50.0f;
                    effect->angle70 = 1.5707964f;
                } else {
                    effect->position.z = obj->position.z + 50.0f;
                    effect->angle70 = -1.5707964f;
                }
                fn_800EA618(effect->link250, self, 0);
                self->object820 = effect;
            }
        }
        break;
    case 1:
        fn_800EE084(self);
        obj = fn_8009F8A4(0x30, self->id95);
        if (obj != NULL) {
            obj->flags7A8 |= 0x10;
        }
        obj = fn_8009F8A4(0x31, self->id95);
        if (obj != NULL) {
            obj->flags7A8 |= 0x10;
        }
        self->position.y += push.y;
        fn_800E9730(self->value304, &push, 1, 0);
        fn_800EDDDC(self);
        if (self->position.y - self->value7B0 >= 2300.0f) {
            self->position.y = self->value7B0 + 2300.0f;
            GAME->flagsA90 &= ~0x10000;
            self->state91++;
            obj = fn_8009F8A4(0x30, self->id95);
            if (obj != NULL) {
                obj->kind90 = 1;
                obj->state91 = 1;
                obj->state92 = 0;
            }
            obj = fn_8009F8A4(0x31, self->id95);
            if (obj != NULL) {
                obj->kind90 = 1;
                obj->state91 = 2;
                obj->state92 = 0;
            }
            fn_8019C7CC(self->object820);
            fn_80129D10(1, 3);
        }
        break;
    case 2:
        for (i = 0; i <= 3; i++) {
            BIT_SET(self->flags17C, i + 1);
            BIT_CLEAR(self->flags17C, i + 5);
        }
        self->timerA4 -= dt;
        if (self->timerA4 < 0.0f) {
            obj = fn_8009F8A4(0x30, self->id95);
            if (obj != NULL) {
                obj->flags790 &= ~0x4000;
            }
            self->timerA4 = 15.0f;
            if (self->flags17C[0] & 0x80000) {
                self->flags17C[0] &= ~0x400000;
                self->flags17C[0] |= 0x200000;
                self->flags17C[0] &= ~0x80000;
                self->flags17C[0] |= 0x40000;
            } else {
                self->flags17C[0] &= ~0x200000;
                self->flags17C[0] |= 0x400000;
                self->flags17C[0] |= 0x80000;
                self->flags17C[0] &= ~0x40000;
            }
        }
        break;
    }
}

/* The entity it is called with is not used. */
void fn_800EDDDC(Actor *self)
{
    Actor *entity = GAME->entitiesC78;
    GameVec3 push = lbl_802024A4;
    Actor *player = (Actor *)&lbl_802C6280;
    Actor *held = player->objectB28;

    while (entity != NULL) {
        u8 type = entity->state94;

        if ((type == 0 || type == 8) && entity->flags7E8 < 0) {
            entity->position.y += push.y;
        }
        entity = entity->next784;
    }
    if (held != NULL) {
        held->values770[8] = push.y;
    }
    if (player->flags7E8 < 0) {
        player->position.y += push.y;
    }
}
